/*
 * Copyright (C) 2019 by Sukchan Lee <acetcom@gmail.com>
 *
 * This file is part of Open5GS.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define SERVER_PORT 55555
#define BUFFER_SIZE 4096

#include "linux-setup.h"
#include <net/if.h>
#include "ogs-core.h"
#include "ogs-tun.h"
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "/tmp/tun_service.sock"
#define RESPONSE_OK "OK"
#define RESPONSE_SUCCESS "SUCCESS"

// static int uds_client_fd = -1;
// static int tun_fd = -1;
// static char tun_ifname[IFNAMSIZ] = "ogstun"; // Default TUN interface name
//

int connect_to_server(void) {
  int sockfd;
  struct sockaddr_in serv_addr;

  // Create IPv4 socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return -1;
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(SERVER_PORT);
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    close(sockfd);
    return -1;
  }

  return sockfd;
}

int send_packet(int sockfd, const void *buf, size_t len) {
  ssize_t sent = send(sockfd, buf, len, 0);
  if (sent < 0) {
    perror("send");
    return -1;
  }
  return sent;
}

int recv_packet(int sockfd, void *buf, size_t len) {
  ssize_t recvd = recv(sockfd, buf, len, 0);
  if (recvd < 0) {
    perror("recv");
    return -1;
  }
  return recvd;
}

/**
 * Helper function to send a command to the UDS server.
 */
// static int uds_send_command(const char *command) {
//   if (write(uds_client_fd, command, strlen(command)) < 0) {
//     ogs_error("Failed to send command: %s", command);
//     return OGS_ERROR;
//   }
//   return OGS_OK;
// }

/**
 * Helper function to read the response from the UDS server.
 */
// static int uds_read_response(char *response, size_t response_size) {
//   ssize_t bytes_read = read(uds_client_fd, response, response_size - 1);
//   if (bytes_read <= 0) {
//     ogs_error("Failed to read response from UDS server");
//     return OGS_ERROR;
//   }
//   response[bytes_read] = '\0'; // Null-terminate the response
//   return OGS_OK;
// }

/**
 * Establish a connection to the UDS server.
 */
// int uds_connect(void) {
//   struct sockaddr_un addr;
//   char buffer[BUFFER_SIZE];
//   char response[BUFFER_SIZE];
//
//   if (uds_client_fd != -1 && tun_fd != -1) {
//     // Already connected and TUN interface is open
//     return OGS_OK;
//   }
//
//   uds_client_fd = socket(AF_UNIX, SOCK_STREAM, 0);
//   if (uds_client_fd < 0) {
//     ogs_error("Failed to create UDS socket");
//     return OGS_ERROR;
//   }
//
//   memset(&addr, 0, sizeof(addr));
//   addr.sun_family = AF_UNIX;
//   strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);
//
//   if (connect(uds_client_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
//     ogs_error("Failed to connect to UDS server");
//     close(uds_client_fd);
//     uds_client_fd = -1;
//     return OGS_ERROR;
//   }
//
//   // Send the OPEN_TUN command only if the TUN interface is not opened
//   if (tun_fd == -1) {
//     snprintf(buffer, sizeof(buffer), "OPEN_TUN %s 0\n", tun_ifname);
//     if (write(uds_client_fd, buffer, strlen(buffer)) < 0) {
//       ogs_error("Failed to send OPEN_TUN command");
//       close(uds_client_fd);
//       uds_client_fd = -1;
//       return OGS_ERROR;
//     }
//
//     // Read the response from the server
//     ssize_t read_bytes = read(uds_client_fd, response, sizeof(response) - 1);
//     if (read_bytes <= 0) {
//       ogs_error("Failed to read response from UDS server");
//       close(uds_client_fd);
//       uds_client_fd = -1;
//       return OGS_ERROR;
//     }
//
//     response[read_bytes] = '\0'; // Null-terminate the response
//
//     // Parse the TUN file descriptor from the response
//     if (strncmp(response, "OK", 2) == 0) {
//       if (sscanf(response + 3, "%d", &tun_fd) == 1) {
//         ogs_debug("Connected to UDS server, TUN FD: %d (Interface: %s)", tun_fd,
//                   tun_ifname);
//         return OGS_OK; // Return OGS_OK for compatibility
//       }
//     }
//
//     ogs_error("Invalid response from UDS server: %s", response);
//     close(uds_client_fd);
//     uds_client_fd = -1;
//     return OGS_ERROR;
//   }
//
//   return OGS_OK;
// }

// /**
//  * Disconnect from the UDS server.
//  */
// void uds_disconnect(void) {
//   if (uds_client_fd != -1) {
//     close(uds_client_fd);
//     uds_client_fd = -1;
//   }
// }

/**
 * Open a TUN device via the UDS server.
 */
int ogs_tun_open(char *ifname, int len, int is_tap) {
    int sockfd = connect_to_server();
    if (sockfd < 0) {
        ogs_error("Failed to connect to proxy server");
        return INVALID_SOCKET;
    }

    // Optionally send interface name to the server if protocol requires
    if (ifname && len > 0) {
        if (send_packet(sockfd, ifname, len) != len) {
            ogs_error("Failed to send interface name to proxy server");
            close(sockfd);
            return INVALID_SOCKET;
        }
    }

    ogs_debug("Successfully connected to proxy server: %d (Interface: %s)", sockfd, ifname);
    return sockfd;
}

/**
 * Close a TUN device via the UDS server.
 */
// int ogs_tun_close(ogs_socket_t tun_fd) {
//   char buffer[BUFFER_SIZE];
//   char response[BUFFER_SIZE];
//
//   if (uds_connect() != OGS_OK) {
//     return OGS_ERROR;
//   }
//
//   snprintf(buffer, sizeof(buffer), "CLOSE_TUN\n");
//
//   if (uds_send_command(buffer) != OGS_OK) {
//     return OGS_ERROR;
//   }
//
//   if (uds_read_response(response, sizeof(response)) != OGS_OK) {
//     return OGS_ERROR;
//   }
//
//   if (strncmp(response, RESPONSE_SUCCESS, strlen(RESPONSE_SUCCESS)) == 0) {
//     uds_disconnect();
//     return OGS_OK;
//   }
//
//   ogs_error("Failed to close TUN device: %s", response);
//   return OGS_ERROR;
// }

// int uds_get_tun_fd(void) {
//   if (tun_fd < 0) {
//     ogs_error("TUN FD is not available. Ensure uds_connect() is called first.");
//     return -1; // Return an invalid FD
//   }
//   return tun_fd;
// }
//
//

/**
 * Set the IP address for the TUN interface (currently a placeholder).
 */
int ogs_tun_set_ip(char *ifname, ogs_ipsubnet_t *gw, ogs_ipsubnet_t *sub) {
  // Placeholder for setting IP on TUN interface
  return OGS_OK;
}
