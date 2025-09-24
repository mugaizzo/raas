#include <fcntl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <linux/if_tun.h>
#include <net/if.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SERVER_PORT 55555
#define BUFFER_SIZE 4096

int open_tun_interface(char *ifname, int is_tap);
int close_tun_interface(int tun_fd);
void handle_client(int client_fd, int *tun_fd);

// Function to open a TUN interface
int open_tun_interface(char *ifname, int is_tap) {
  struct ifreq ifr;
  int tun_fd;

  // Open the TUN/TAP device
  if ((tun_fd = open("/dev/net/tun", O_RDWR)) < 0) {
    perror("Failed to open /dev/net/tun");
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
    perror("Failed to configure TUN/TAP interface");
    close(tun_fd);
    return -1;
  }

  // Return the file descriptor of the TUN/TAP interface
  printf("TUN interface %s opened successfully\n", ifr.ifr_name);
  strncpy(ifname, ifr.ifr_name, IFNAMSIZ);
  return tun_fd;
}

// Function to close the TUN interface
int close_tun_interface(int tun_fd) {
  if (close(tun_fd) < 0) {
    perror("Failed to close TUN interface");
    return -1;
  }
  printf("TUN interface closed successfully\n");
  return 0;
}

void handle_client(int client_fd, int *tun_fd) {
  char buffer[BUFFER_SIZE];
  ssize_t read_bytes;

  while ((read_bytes = read(client_fd, buffer, sizeof(buffer) - 1)) > 0) {
    buffer[read_bytes] = '\0'; // Null-terminate the buffer

    if (strncmp(buffer, "OPEN_TUN", 8) == 0) {
      // Logic for opening a TUN interface
      char ifname[IFNAMSIZ] = {0};
      int is_tap;
      sscanf(buffer + 9, "%s %d", ifname, &is_tap);
      int local_tun_fd = open_tun_interface(ifname, is_tap);
      if (local_tun_fd < 0) {
        write(client_fd, "ERROR\n", 6);
      } else {
        char response[BUFFER_SIZE];
        snprintf(response, sizeof(response), "OK %d\n", local_tun_fd);
        write(client_fd, response, strlen(response));
      }
    } else if (strncmp(buffer, "CLOSE_TUN", 9) == 0) {
      // Logic for closing the TUN interface
      if (*tun_fd < 0) {
        write(client_fd, "ERROR\n", 6);
      } else if (close_tun_interface(*tun_fd) < 0) {
        write(client_fd, "ERROR\n", 6);
      } else {
        *tun_fd = -1;
        write(client_fd, "OK\n", 3);
      }
    } else if (strncmp(buffer, "READ_TUN", 8) == 0) {
      // Logic for reading from the TUN interface
      char tun_buffer[BUFFER_SIZE];
      ssize_t bytes_read = read(*tun_fd, tun_buffer, sizeof(tun_buffer));
      if (bytes_read < 0) {
        perror("Failed to read from TUN interface");
        write(client_fd, "ERROR\n", 6);
      } else {
        write(client_fd, tun_buffer, bytes_read);
      }
    } else if (strncmp(buffer, "WRITE_TUN", 9) == 0) {
      // Logic for writing to the TUN interface
      char *data_start = strchr(buffer, '\n');
      if (!data_start) {
        write(client_fd, "ERROR\n", 6); // No data found
        continue;
      }

      // Skip the newline to get to the data
      data_start++;
      ssize_t data_len = strlen(data_start);

      if (write(*tun_fd, data_start, data_len) < 0) {
        perror("Failed to write to TUN interface");
        write(client_fd, "ERROR\n", 6);
      } else {
        write(client_fd, "OK\n", 3);
      }
    } else {
      // Unknown command
      write(client_fd, "UNKNOWN\n", 8);
    }
  }

  if (read_bytes < 0) {
    perror("Error reading from client connection");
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
    perror("Failed to create socket");
    exit(EXIT_FAILURE);
  }

  // Allow address reuse
  int opt = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    perror("setsockopt(SO_REUSEADDR) failed");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the port
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(SERVER_PORT);

  if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("Failed to bind socket");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 5) < 0) {
    perror("Failed to listen on socket");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  printf("IPv4 server listening on port %d\n", SERVER_PORT);

  while (1) {
    // Accept a new client connection
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_fd < 0) {
      perror("Failed to accept client connection");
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
