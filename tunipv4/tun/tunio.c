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
    int sockfd = connect_to_server();
    char command[128];
    char response[BUFFER_SIZE];
    ssize_t read_bytes;

    // Connect to the server if not already connected
    if (sockfd < 0) {
        perror("Failed to connect to server");
        return NULL;
    }

    // Send READ_TUN command to the server
    snprintf(command, sizeof(command), "READ_TUN %d", BUFFER_SIZE);
    if (send_packet(sockfd, command, strlen(command)) < 0) {
        perror("Failed to send READ_TUN command");
        close(sockfd);
        return NULL;
    }

    // Read the response from the server
    read_bytes = recv_packet(sockfd, response, sizeof(response));
    if (read_bytes <= 0) {
        perror("Failed to read response from server");
        close(sockfd);
        return NULL;
    }

    // Allocate a new packet from the packet pool
    ogs_pkbuf_t *pkbuf = ogs_pkbuf_alloc(packet_pool, OGS_MAX_PKT_LEN);
    if (!pkbuf) {
        fprintf(stderr, "Failed to allocate packet buffer\n");
        close(sockfd);
        return NULL;
    }
    ogs_pkbuf_reserve(pkbuf, OGS_TUN_MAX_HEADROOM);
    ogs_pkbuf_put(pkbuf, OGS_MAX_PKT_LEN - OGS_TUN_MAX_HEADROOM);

    // Copy the received data into the packet buffer
    memcpy(pkbuf->data, response, read_bytes);
    pkbuf->len = read_bytes;

    close(sockfd);
    return pkbuf;
}

int ogs_tun_write(ogs_socket_t fd, ogs_pkbuf_t *pkbuf) {
    int sockfd = connect_to_server();
    char command[COMMAND_BUFFER_SIZE];
    ssize_t written_bytes;

    // Connect to the server if not already connected
    if (sockfd < 0) {
        perror("Failed to connect to server");
        return -1;
    }

    // Construct the WRITE_TUN command
    snprintf(command, sizeof(command), "WRITE_TUN %d\n", pkbuf->len);

    // Send the WRITE_TUN command to the server
    if (send_packet(sockfd, command, strlen(command)) < 0) {
        fprintf(stderr, "Failed to send WRITE_TUN command on sockfd=%d\n", sockfd);
        perror("Error details");
        close(sockfd);
        return -1;
    }

    // Send the actual data to the server
    written_bytes = send_packet(sockfd, pkbuf->data, pkbuf->len);
    if (written_bytes < 0) {
        perror("Failed to write data to server");
        close(sockfd);
        return -1;
    } else if (written_bytes != pkbuf->len) {
        fprintf(stderr, "Partial write to server: expected %d, wrote %zd\n",
                pkbuf->len, written_bytes);
        close(sockfd);
        return -1;
    }

    close(sockfd);
    return 0; // Success
}
