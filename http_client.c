#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
// to convert network addresses
#include <arpa/inet.h>
#include <unistd.h>

// cmd-line argument count, list of actual cmd-line arguments
int main(int argc, char *argv[]) {

  // get address of server from arg and store it in pointer
  char *address;
  address = argv[1];

  int client_socket;
  client_socket = socket(AF_INET, SOCK_STREAM, 0);

  // connect to an address
  struct sockaddr_in remote_address;
  remote_address.sin_family = AF_INET;
  remote_address.sin_port = htons(80); // most web servers run on 80

  // remote_address is our structure storing address info
  // sin_addr is a struct storing real address info
  // that will get converted from the ip that we pass to
  // this program we run it from cmd-line
  inet_aton(address, &remote_address.sin_addr.s_addr);

  connect(client_socket, (struct sockaddr *) &remote_address, sizeof(remote_address));

  char request[] = "GET / HTTP/1.1\r\n\r\n";
  char response[4096];

  // socket connection made, send HTTP request, receive response
  send(client_socket, request, sizeof(request), 0);
  recv(client_socket, &response, sizeof(response), 0);

  printf("Response from the server: %s\n", response);
  close(client_socket);

}
