#include <arpa/inet.h>
#include <fcntl.h>
#include <linux/if_tun.h>
#include <net/if.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SERVER_PORT 55555
#define BUFFER_SIZE 4096
static int g_tun_fd = -1;
int open_tun_interface(char *ifname, int is_tap);
int close_tun_interface(int tun_fd);
void handle_client(int client_fd, int *tun_fd);

// Function to open a TUN interface
int open_tun_interface(char *ifname, int is_tap) {
  struct ifreq ifr;
  int tun_fd;

  // If already opened, just return the current FD
  if (g_tun_fd >= 0) {
    // fprintf(stderr, "Reusing existing /dev/net/tun (fd=%d)\n", g_tun_fd);
    return g_tun_fd;
  }

  // Open the TUN/TAP device
  if ((tun_fd = open("/dev/net/tun", O_RDWR)) < 0) {
    //perror("Failed to open /dev/net/tun");
    return -1;
  }

  // Clear the ifreq structure
  memset(&ifr, 0, sizeof(ifr));

  // Specify if TUN or TAP mode
  ifr.ifr_flags = is_tap ? IFF_TAP : IFF_TUN;

  // Set the interface name
  if (*ifname) {
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ);
  }

  // Configure the TUN/TAP interface
  if (ioctl(tun_fd, TUNSETIFF, (void *)&ifr) < 0) {
    //perror("Failed to configure TUN/TAP interface");
    close(tun_fd);
    return -1;
  }

  // Cache and return the file descriptor of the TUN/TAP interface
  g_tun_fd = tun_fd;
  // fprintf(stderr, "TUN interface %s opened successfully\n", ifr.ifr_name);
  strncpy(ifname, ifr.ifr_name, IFNAMSIZ);
  return tun_fd;
}

// Function to close the TUN interface
int close_tun_interface(int tun_fd) {
  if (close(tun_fd) < 0) {
    //// perror("Failed to close TUN interface");
    return -1;
  }
  if (tun_fd == g_tun_fd) {
    g_tun_fd = -1;
  }
  // fprintf(stderr, "TUN interface closed successfully\n");
  return 0;
}

void handle_client(int client_fd, int *tun_fd) {
  char inbuf[BUFFER_SIZE];
  size_t in_len = 0;

  for (;;) {
    // Fill input buffer if we don't have a full line yet
    if (memchr(inbuf, '\n', in_len) == NULL) {
      if (in_len == sizeof(inbuf)) {
        // Line too long or garbage; reset buffer
        // fprintf(stderr,
        //         "[SERVER] ERROR: command line too long, resetting buffer\n");
        in_len = 0;
      }
      ssize_t r = read(client_fd, inbuf + in_len, sizeof(inbuf) - in_len);
      if (r <= 0) {
        if (r < 0)
          //// perror("Error reading from client connection");
        break; // connection closed or error
      }
      in_len += (size_t)r;
    }

    // Process as many complete lines as we have
    size_t pos = 0;
    while (1) {
      char *nl = memchr(inbuf + pos, '\n', in_len - pos);
      if (!nl) {
        // Move unprocessed bytes to front
        if (pos > 0 && pos < in_len) {
          memmove(inbuf, inbuf + pos, in_len - pos);
          in_len -= pos;
        } else if (pos >= in_len) {
          in_len = 0;
        }
        break; // need more data
      }

      size_t line_start = pos;
      size_t line_len = (size_t)(nl - (inbuf + pos)); // exclude '\n'
      size_t header_end = (size_t)((nl - inbuf) + 1); // index after '\n'

      // Copy line into a temporary, null-terminated buffer for parsing
      char line[256];
      size_t cpy = line_len < sizeof(line) - 1 ? line_len : sizeof(line) - 1;
      memcpy(line, inbuf + line_start, cpy);
      line[cpy] = '\0';

      if (line_len >= 8 && strncmp(line, "OPEN_TUN", 8) == 0) {
        char ifname[IFNAMSIZ] = {0};
        int is_tap = 0;
        const char *args = line + 8;
        if (*args == ' ')
          args++;
        if (sscanf(args, "%15s %d", ifname, &is_tap) != 2) {
          write(client_fd, "ERROR\n", 6);
          pos = header_end;
          continue;
        }
        int local_tun_fd = open_tun_interface(ifname, is_tap);
        if (local_tun_fd < 0) {
          write(client_fd, "ERROR\n", 6);
        } else {
          *tun_fd = local_tun_fd;
          write(client_fd, "OK\n", 3);
        }
        pos = header_end;
        continue;
      }

      if (line_len >= 9 && strncmp(line, "CLOSE_TUN", 9) == 0) {
        if (*tun_fd < 0) {
          write(client_fd, "ERROR\n", 6);
        } else if (close_tun_interface(*tun_fd) < 0) {
          write(client_fd, "ERROR\n", 6);
        } else {
          *tun_fd = -1;
          write(client_fd, "OK\n", 3);
        }
        pos = header_end;
        continue;
      }

      if (line_len >= 8 && strncmp(line, "READ_TUN", 8) == 0) {
        if (*tun_fd < 0) {
          write(client_fd, "ERROR\n", 6);
          pos = header_end;
          continue;
        }
        char tun_buffer[BUFFER_SIZE];
        ssize_t bytes_read = read(*tun_fd, tun_buffer, sizeof(tun_buffer));
        if (bytes_read < 0) {
          //perror("Failed to read from TUN interface");
          write(client_fd, "ERROR\n", 6);
        } else if (bytes_read == 0) {
          // No data; send empty frame
          // Note: client must handle this case
        } else {
          // Send raw payload back to client
          size_t off = 0;
          while (off < (size_t)bytes_read) {
            ssize_t w =
                write(client_fd, tun_buffer + off, (size_t)bytes_read - off);
            if (w < 0) {
              //perror("[SERVER] ERROR: Failed to send READ_TUN payload");
              break;
            }
            off += (size_t)w;
          }
        }
        pos = header_end;
        continue;
      }

      if (line_len >= 9 && strncmp(line, "WRITE_TUN", 9) == 0) {
        if (*tun_fd < 0) {
          write(client_fd, "ERROR\n", 6);
          pos = header_end;
          continue;
        }

        // Parse data length
        size_t data_len = 0;
        const char *args = line + 9;
        if (*args == ' ')
          args++;
        if (sscanf(args, "%zu", &data_len) != 1) {
          write(client_fd, "ERROR\n", 6);
          pos = header_end;
          continue;
        }

        // Consume any payload already in buffer after the header
        size_t avail = in_len - header_end;
        size_t to_write = avail > data_len ? data_len : avail;

        size_t written = 0;
        while (written < to_write) {
          ssize_t w =
              write(*tun_fd, inbuf + header_end + written, to_write - written);
          if (w < 0) {
            //perror("[SERVER] ERROR: Failed to write initial chunk to TUN");
            write(client_fd, "ERROR\n", 6);
            // Drop this command; compact remaining bytes (if any) and resync
            size_t consumed_up_to = header_end + to_write;
            size_t leftover = in_len - consumed_up_to;
            if (leftover > 0)
              memmove(inbuf, inbuf + consumed_up_to, leftover);
            in_len = leftover;
            pos = 0;
            goto next_iteration;
          }
          written += (size_t)w;
        }

        size_t remaining = data_len - to_write;

        // Stream the remaining payload directly from socket to TUN without
        // over-reading
        while (remaining > 0) {
          char io_buf[BUFFER_SIZE];
          size_t chunk =
              remaining > sizeof(io_buf) ? sizeof(io_buf) : remaining;
          ssize_t rpay = read(client_fd, io_buf, chunk);
          if (rpay <= 0) {
            //perror("[SERVER] ERROR: Failed to read WRITE_TUN payload");
            write(client_fd, "ERROR\n", 6);
            // Compact any unprocessed bytes in input buffer
            {
              size_t consumed_up_to = header_end + to_write;
              size_t leftover = in_len - consumed_up_to;
              if (leftover > 0)
                memmove(inbuf, inbuf + consumed_up_to, leftover);
              in_len = leftover;
              pos = 0;
            }
            goto next_iteration;
          }

          size_t off = 0;
          while (off < (size_t)rpay) {
            ssize_t w = write(*tun_fd, io_buf + off, (size_t)rpay - off);
            if (w < 0) {
              //perror("[SERVER] ERROR: Failed to write payload chunk to TUN");
              write(client_fd, "ERROR\n", 6);
              // Compact buffer state
              {
                size_t consumed_up_to = header_end + to_write;
                size_t leftover = in_len - consumed_up_to;
                if (leftover > 0)
                  memmove(inbuf, inbuf + consumed_up_to, leftover);
                in_len = leftover;
                pos = 0;
              }
              goto next_iteration;
            }
            off += (size_t)w;
            remaining -= (size_t)w;
          }
        }

        // We may still have leftover bytes in inbuf beyond the consumed payload
        {
          size_t consumed_up_to = header_end + to_write;
          size_t leftover = in_len - consumed_up_to;
          if (leftover > 0)
            memmove(inbuf, inbuf + consumed_up_to, leftover);
          in_len = leftover;
          pos = 0;
        }

        // Acknowledge success
        {
          const char ok[] = "OK\n";
          size_t off = 0;
          while (off < sizeof(ok) - 1) {
            ssize_t w = write(client_fd, ok + off, (sizeof(ok) - 1) - off);
            if (w < 0) {
              //perror("[SERVER] ERROR: Failed to send WRITE_TUN ACK");
              break;
            }
            off += (size_t)w;
          }
        }

      next_iteration:
        continue;
      }

      // Unknown command: consume the line and reply
      write(client_fd, "ERROR\n", 6);
      pos = header_end;
    }
  }
}

int main(void) {
  int server_fd, client_fd;
  struct sockaddr_in addr, client_addr;
  int tun_fd = -1;
  socklen_t client_addr_len = sizeof(client_addr);

  // Create the IPv4 Socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    //perror("Failed to create socket");
    exit(EXIT_FAILURE);
  }

  // Allow address reuse
  int opt = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    //perror("setsockopt(SO_REUSEADDR) failed");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the port
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(SERVER_PORT);

  if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    //perror("Failed to bind socket");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 5) < 0) {
    //perror("Failed to listen on socket");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // fprintf(stderr, "IPv4 server listening on port %d\n", SERVER_PORT);

  while (1) {
    // Accept a new client connection
    client_fd =
        accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_fd < 0) {
      //perror("Failed to accept client connection");
      continue;
    }

    // Handle the client connection
    handle_client(client_fd, &tun_fd);

    // Close the client connection
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return 0;
}
