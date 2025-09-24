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
  int sockfd = fd;
  char command[128];
  char response[BUFFER_SIZE];
  ssize_t read_bytes;

  if (sockfd < 0) {
    // perror("Invalid socket fd for ogs_tun_read");
    return NULL;
  }

  // Request a read from the proxy
  snprintf(command, sizeof(command), "READ_TUN %d\n", BUFFER_SIZE);
  if (send_packet(sockfd, command, strlen(command)) < 0) {
    // perror("Failed to send READ_TUN command");
    return NULL;
  }

  // Receive payload (raw frame)
  read_bytes = recv_packet(sockfd, response, sizeof(response));
  if (read_bytes <= 0) {
    // perror("Failed to read response from server");
    return NULL;
  }

  // Allocate and fill pkbuf
  ogs_pkbuf_t *pkbuf = ogs_pkbuf_alloc(packet_pool, OGS_MAX_PKT_LEN);
  if (!pkbuf) {
    // fprintf(stderr, "Failed to allocate packet buffer\n");
    return NULL;
  }
  ogs_pkbuf_reserve(pkbuf, OGS_TUN_MAX_HEADROOM);
  ogs_pkbuf_put(pkbuf, (uint16_t)read_bytes);
  memcpy(pkbuf->data, response, (size_t)read_bytes);

  return pkbuf;
}

int ogs_tun_write(ogs_socket_t fd, ogs_pkbuf_t *pkbuf) {
  int sockfd = fd;
  char command[COMMAND_BUFFER_SIZE];

  if (sockfd < 0) {
    // perror("[CLIENT] Invalid socket fd for ogs_tun_write");
    return -1;
  }

  int hdr_len =
      snprintf(command, sizeof(command), "WRITE_TUN %d\n", (int)pkbuf->len);
  // fprintf(stderr, "[CLIENT] Sending WRITE_TUN header: '%s' (len=%d)\n",
  // command,
  //         hdr_len);
  if (hdr_len <= 0 || send_packet(sockfd, command, (size_t)hdr_len) < 0) {
    // fprintf(stderr, "[CLIENT] Failed to send WRITE_TUN command on
    // sockfd=%d\n",
    //          sockfd);
    return -1;
  }

  ssize_t total = 0;
  const uint8_t *p = pkbuf->data;
  while (total < (ssize_t)pkbuf->len) {
    ssize_t n = send_packet(sockfd, p + total, (size_t)(pkbuf->len - total));
    // fprintf(stderr, "[CLIENT] Sent %zd bytes of payload (total sent:
    // %zd)\n", n,
    //         total + n);
    if (n < 0) {
      // perror("[CLIENT] Failed to write data to server");
      return -1;
    }
    total += n;
  }

  char resp[16];
  int r = recv_packet(sockfd, resp, sizeof(resp));
  if (r <= 0) {
    // perror("[CLIENT] No ACK from server after WRITE_TUN");
    return -1;
  }
  resp[r] = '\0';
  // fprintf(stderr, "[CLIENT] Received ACK from server: '%s'
  // (len=%d)\n", resp,
  //          r);

  if (strcmp(resp, "OK\n") == 0) {
    // success
  } else if (strcmp(resp, "UNKNOWN\n") == 0) {
    // fprintf(stderr, "[CLIENT] Server returned UNKNOWN for
    // WRITE_TUN\n");
    return -1;
  } else if (strcmp(resp, "ERROR\n") == 0) {
    // fprintf(stderr, "[CLIENT] Server returned ERROR for
    // WRITE_TUN\n");
    return -1;
  } else {
    // fprintf(stderr, "[CLIENT] Unexpected server response: '%s'\n",
    // resp);
    return -1;
  }
  return 0;
}
