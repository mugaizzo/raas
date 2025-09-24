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

#include "linux-setup.h"
#include "ogs-tun.h"
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "/tmp/tun_service.sock"
#define BUFFER_SIZE 4096
#define COMMAND_BUFFER_SIZE 512
#undef OGS_LOG_DOMAIN
#define OGS_LOG_DOMAIN __ogs_sock_domain

ogs_pkbuf_t *ogs_tun_read(ogs_socket_t fd, ogs_pkbuf_pool_t *packet_pool) {
  int uds_fd = uds_get_tun_fd();
  char command[128];
  char response[BUFFER_SIZE];
  ssize_t read_bytes;

  // Connect to UDS if not already connected
  if (uds_fd < 0) {
    perror("Failed to connect to UDS");
    return NULL;
  }
  // Send READ_TUN command to the UDS server
  snprintf(command, sizeof(command), "READ_TUN %d", BUFFER_SIZE);
  if (write(uds_fd, command, strlen(command)) < 0) {
    perror("Failed to send READ_TUN command");
    return NULL;
  }

  // Read the response from the UDS server
  read_bytes = read(uds_fd, response, sizeof(response));
  if (read_bytes <= 0) {
    perror("Failed to read response from UDS server");
    return NULL;
  }

  // Allocate a new packet from the packet pool
  ogs_pkbuf_t *pkbuf = ogs_pkbuf_alloc(packet_pool, OGS_MAX_PKT_LEN);
  if (!pkbuf) {
    fprintf(stderr, "Failed to allocate packet buffer\n");
    return NULL;
  }
  ogs_pkbuf_reserve(pkbuf, OGS_TUN_MAX_HEADROOM);
  ogs_pkbuf_put(pkbuf, OGS_MAX_PKT_LEN - OGS_TUN_MAX_HEADROOM);
  // Copy the received data into the packet buffer
  memcpy(pkbuf->data, response, read_bytes);
  pkbuf->len = read_bytes;

  return pkbuf;
}

int ogs_tun_write(ogs_socket_t fd, ogs_pkbuf_t *pkbuf) {
  int uds_fd = uds_get_tun_fd();
  char command[COMMAND_BUFFER_SIZE];
  ssize_t written_bytes;

  // Connect to UDS if not already connected
  if (uds_fd < 0) {
    perror("Failed to connect to UDS");
    return -1;
  }

  // Construct the WRITE_TUN command
  snprintf(command, sizeof(command), "WRITE_TUN %d\n", pkbuf->len);

  // Send the WRITE_TUN command to the UDS server
  if (write(uds_fd, command, strlen(command)) < 0) {
    fprintf(stderr, "Failed to send WRITE_TUN command on uds_fd=%d\n", uds_fd);
    perror("Error details");
    return -1;
  }

  // Send the actual data to the UDS server
  written_bytes = write(uds_fd, pkbuf->data, pkbuf->len);
  if (written_bytes < 0) {
    perror("Failed to write data to UDS server");
    return -1;
  } else if (written_bytes != pkbuf->len) {
    fprintf(stderr, "Partial write to UDS server: expected %d, wrote %zd\n",
            pkbuf->len, written_bytes);
    return -1;
  }

  return 0; // Success
}
