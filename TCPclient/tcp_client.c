#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>

// a structure for storing address info
#include <netinet/in.h>

int main() {

  // create socket
  int network_socket;
  network_socket = socket(AF_INET, SOCK_STREAM, 0);

  // specify an address for socket
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  // (pass actual port number then it takes care
  // of converting it in appropriate data format
  // -> our structure can understand the port number
  // -> we know where we connect to)
  server_address.sin_port = htons(9002);
  // contains field holding addr itself (s_addr)
  server_address.sin_addr.s_addr = INADDR_ANY;

  int connection_status = connect(network_socket, (struct sockaddr *) &server_address,
          sizeof (server_address));

  if (connection_status == -1) {
    printf("There was an error making a connection to the remote socket \n\n");
  }

  // receive data from server
  char server_response[256];
  recv(network_socket, &server_response, sizeof(server_response), 0);

  // print out the server's response
  printf("The server sent the data: %s\n", server_response);

  // close socket
  close(network_socket);
  return 0;
}
