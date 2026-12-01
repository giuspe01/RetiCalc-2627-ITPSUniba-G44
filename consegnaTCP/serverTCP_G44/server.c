#if defined WIN32 || defined _WIN32
#include <winsock.h>
typedef int socklen_t;
#else
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#define closesocket close
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "protocol.h"

void ErrorHandler(char *errorMessage) {
	printf("%s", errorMessage);
}

void ClearWinSock() {
#if defined WIN32 || defined _WIN32
	WSACleanup();
#endif
}

// riceve esattamente len byte: una sola recv() potrebbe restituirne di meno
int RecvAll(int sock, char *buf, int len) {
	int totalBytesRcvd = 0;
	int bytesRcvd;
	while (totalBytesRcvd < len) {
		bytesRcvd = recv(sock, buf + totalBytesRcvd, len - totalBytesRcvd, 0);
		if (bytesRcvd <= 0) {
			return bytesRcvd;  // errore o connessione chiusa
		}
		totalBytesRcvd += bytesRcvd;
	}
	return totalBytesRcvd;
}

int main(int argc, char *argv[]) {
	setvbuf(stdout, NULL, _IONBF, 0);

	// la porta si puo' passare come argomento, altrimenti si usa quella di default
	int port = PROTOPORT;
	if (argc > 1) {
		port = atoi(argv[1]);
	}
	if (port <= 0 || port > 65535) {
		printf("Numero di porta non valido: %s\n", argv[1]);
		return -1;
	}

#if defined WIN32 || defined _WIN32
	WSADATA wsa_data;
	if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
		printf("Errore in WSAStartup()\n");
		return -1;
	}
#endif

	// creazione della socket
	int my_socket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (my_socket < 0) {
		ErrorHandler("Creazione della socket fallita.\n");
		ClearWinSock();
		return -1;
	}

	// assegnazione dell'indirizzo alla socket
	struct sockaddr_in sad;
	memset(&sad, 0, sizeof(sad));
	sad.sin_family = AF_INET;
	sad.sin_addr.s_addr = htonl(INADDR_ANY);
	sad.sin_port = htons(port);
	if (bind(my_socket, (struct sockaddr*) &sad, sizeof(sad)) < 0) {
		ErrorHandler("bind() fallita.\n");
		closesocket(my_socket);
		ClearWinSock();
		return -1;
	}

	// la socket si mette in ascolto
	if (listen(my_socket, QLEN) < 0) {
		ErrorHandler("listen() fallita.\n");
		closesocket(my_socket);
		ClearWinSock();
		return -1;
	}

	struct sockaddr_in cad;
	socklen_t client_len;
	int client_socket;
	char buffer[BUFFERSIZE];
	operandi num;

	printf("Server in ascolto sulla porta %d...\n", port);

	// il server resta sempre in ascolto
	while (1) {
		client_len = sizeof(cad);
		client_socket = accept(my_socket, (struct sockaddr*) &cad, &client_len);
		if (client_socket < 0) {
			ErrorHandler("accept() fallita.\n");
			continue;
		}
		printf("connesso con il client il cui nome IP: %s\n", inet_ntoa(cad.sin_addr));

		memset(buffer, 0, BUFFERSIZE);
		strcpy(buffer, "connessione avvenuta");
		send(client_socket, buffer, BUFFERSIZE, 0);

		// si ricevono i numeri finche' il client non chiude la connessione
		while (RecvAll(client_socket, (char*) &num, sizeof(num)) > 0) {
			int n1 = ntohl(num.n1);
			int n2 = ntohl(num.n2);
			int n3 = ntohl(num.n3);
			int res = n1 + n2 - n3;
			printf("la somma di %d+%d-%d=%d\n", n1, n2, n3, res);

			memset(buffer, 0, BUFFERSIZE);
			if (res == 100) {
				strcpy(buffer, "QUIT");
			} else {
				sprintf(buffer, "%d", res);
			}
			if (send(client_socket, buffer, BUFFERSIZE, 0) != BUFFERSIZE) {
				ErrorHandler("send() fallita.\n");
				break;
			}
		}

		closesocket(client_socket);
		printf("Client disconnesso. Server in ascolto...\n");
	}

	closesocket(my_socket);
	ClearWinSock();
	return 0;
}
