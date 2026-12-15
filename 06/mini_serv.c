/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_serv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:44:09 by mzouhir           #+#    #+#             */
/*   Updated: 2026/08/04 13:25:39 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/select.h>

int     sockfd = 0, max_fd = 0, g_id = 0;
int     ids[65536];
char    *msgs[65536];

fd_set  active_set, read_set, write_set;
char    buf_read[1001], buf_write[200000];

void    fatal(void)
{
    write(2, "Fatal error\n", 12);
    exit(1);
}

void    send_all(int sender, char *msg)
{
    for (int fd = 0; fd <= max_fd; fd++)
    {
        if (FD_ISSET(fd, &write_set) && fd != sender && fd != sockfd)
            send(fd, msg, strlen(msg), 0);
    }
}

/* Fonction fournie par le sujet */
char    *str_join(char *buf, char *add)
{
    char    *newbuf;
    int     len;

    if (buf == NULL)
        len = 0;
    else
        len = strlen(buf);
    newbuf = malloc(sizeof(*newbuf) * (len + strlen(add) + 1));
    if (newbuf == NULL)
        return (NULL);
    newbuf[0] = 0;
    if (buf != NULL)
        strcat(newbuf, buf);
    free(buf);
    strcat(newbuf, add);
    return (newbuf);
}

/* Fonction fournie par le sujet */
int     extract_message(char **buf, char **msg)
{
    char    *newbuf;
    int     i;

    *msg = NULL;
    if (*buf == NULL)
        return (0);
    i = 0;
    while ((*buf)[i])
    {
        if ((*buf)[i] == '\n')
        {
            newbuf = calloc(1, sizeof(*newbuf) * (strlen(*buf + i + 1) + 1));
            if (newbuf == NULL)
                return (-1);
            strcpy(newbuf, *buf + i + 1);
            *msg = *buf;
            (*msg)[i + 1] = '\0';
            *buf = newbuf;
            return (1);
        }
        i++;
    }
    return (0);
}

void    add_client(void)
{
    struct sockaddr_in  cli;
    socklen_t           len = sizeof(cli);
    int                 connfd = accept(sockfd, (struct sockaddr *)&cli, &len);

    if (connfd < 0)
        return ;
    if (connfd > max_fd)
        max_fd = connfd;
    ids[connfd] = g_id++;
    msgs[connfd] = NULL;
    FD_SET(connfd, &active_set);

    sprintf(buf_write, "server: client %d just arrived\n", ids[connfd]);
    send_all(connfd, buf_write);
}

void    remove_client(int fd)
{
    sprintf(buf_write, "server: client %d just left\n", ids[fd]);
    send_all(fd, buf_write);

    free(msgs[fd]);
    msgs[fd] = NULL;
    FD_CLR(fd, &active_set);
    close(fd);
}

int     main(int argc, char **argv)
{
    if (argc != 2)
    {
        write(2, "Wrong number of arguments\n", 26);
        exit(1);
    }

    struct sockaddr_in  servaddr;
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(2130706433); // 127.0.0.1
    servaddr.sin_port = htons(atoi(argv[1]));

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        fatal();
    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
        fatal();
    if (listen(sockfd, 100) < 0)
        fatal();

    FD_ZERO(&active_set);
    FD_SET(sockfd, &active_set);
    max_fd = sockfd;

    while (1)
    {
        read_set = write_set = active_set;
        if (select(max_fd + 1, &read_set, &write_set, NULL, NULL) < 0)
            continue ;

        for (int fd = 0; fd <= max_fd; fd++)
        {
            if (FD_ISSET(fd, &read_set))
            {
                if (fd == sockfd)
                {
                    add_client();
                    break ;
                }
                else
                {
                    int n = recv(fd, buf_read, 1000, 0);
                    if (n <= 0)
                    {
                        remove_client(fd);
                        break ;
                    }
                    buf_read[n] = '\0';
                    msgs[fd] = str_join(msgs[fd], buf_read);
                    if (!msgs[fd])
                        fatal();

                    char *line = NULL;
                    int ret;
                    while ((ret = extract_message(&msgs[fd], &line)) == 1)
                    {
                        // Remarque : line contient déjà le '\n' à la fin !
                        sprintf(buf_write, "client %d: %s", ids[fd], line);
                        send_all(fd, buf_write);
                        free(line);
                        line = NULL;
                    }
                    if (ret == -1)
                        fatal();
                }
            }
        }
    }
    return (0);
}
