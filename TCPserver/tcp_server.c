#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>

// a structure for storing address info
#include <netinet/in.h>

int main() {
  char server_message[256] = "You have reached the server!";

  // create server socket
  int server_socket;
  server_socket = socket(AF_INET, SOCK_STREAM, 0);

  // define server address structure
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(9002);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // bind the socket to specified IP and port
  bind(server_socket, (struct sockaddr*) &server_address, sizeof (server_address));

  // listen. how many connections can be waiting for this socket at one point in time
  listen(server_socket, 5); // so i set it to 5. important when many traffic.

  int client_socket;
  client_socket = accept(server_socket, NULL, NULL); // nulls are structures that would contain address of client connection
  // then a size.
  // where is client connecting from? 2nd param. itll fill up data of that structure. then the size.
  // since we are using local machine we leave it as null for now.

  // send msg
  send(client_socket, server_message, sizeof(server_message), 0);

  close(server_socket);
  return 0;
}
