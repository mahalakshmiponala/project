#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;

    const char *port_env = getenv("PORT");
    int port = port_env ? atoi(port_env) : 10000;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) return 1;

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address,
             sizeof(address)) < 0) return 1;

    if (listen(server_fd, 10) < 0) return 1;

    printf("Server started on port %d\n", port);
    fflush(stdout);

    while (1)
    {
        client_fd = accept(server_fd, NULL, NULL);

        if (client_fd < 0) continue;

        char request[1024];
        read(client_fd, request, sizeof(request));

        const char *response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Connection: close\r\n\r\n"
            "Happy New Year 2027";

        write(client_fd, response, strlen(response));
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
