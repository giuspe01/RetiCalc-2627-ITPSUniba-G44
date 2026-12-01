#if defined WIN32 || defined _WIN32
#include <winsock.h>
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

int main(void) {
	setvbuf(stdout, NULL, _IONBF, 0);

#if defined WIN32 || defined _WIN32
	WSADATA wsa_data;
	if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
		printf("Errore in WSAStartup()\n");
		return -1;
	}
#endif

	// lettura di IP e porta del server
	char ip[20];
	int port;
	printf("Inserisci l'indirizzo IP del server: ");
	scanf("%19s", ip);
	printf("Inserisci il numero di porta del server: ");
	scanf("%d", &port);

	if (inet_addr(ip) == INADDR_NONE || port <= 0 || port > 65535) {
		ErrorHandler("Indirizzo IP o porta non validi.\n");
		ClearWinSock();
		return -1;
	}

	// creazione della socket
	int c_socket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (c_socket < 0) {
		ErrorHandler("Creazione della socket fallita.\n");
		ClearWinSock();
		return -1;
	}

	// connessione al server
	struct sockaddr_in sad;
	memset(&sad, 0, sizeof(sad));
	sad.sin_family = AF_INET;
	sad.sin_addr.s_addr = inet_addr(ip);
	sad.sin_port = htons(port);
	if (connect(c_socket, (struct sockaddr*) &sad, sizeof(sad)) < 0) {
		ErrorHandler("Connessione al server fallita.\n");
		closesocket(c_socket);
		ClearWinSock();
		return -1;
	}

	// ricezione di "connessione avvenuta"
	char buffer[BUFFERSIZE];
	memset(buffer, 0, BUFFERSIZE);
	if (RecvAll(c_socket, buffer, BUFFERSIZE) <= 0) {
		ErrorHandler("recv() fallita.\n");
		closesocket(c_socket);
		ClearWinSock();
		return -1;
	}
	printf("%s\n", buffer);

	operandi num;
	int n1, n2, n3;
	while (1) {
		printf("Inserisci tre numeri interi n1 n2 n3: ");
		int letti = scanf("%d %d %d", &n1, &n2, &n3);
		if (letti == EOF) {
			break;
		}
		if (letti != 3) {
			printf("Input non valido, riprova.\n");
			int c;
			while ((c = getchar()) != '\n' && c != EOF);  // svuota il buffer di input
			continue;
		}

		num.n1 = htonl(n1);
		num.n2 = htonl(n2);
		num.n3 = htonl(n3);
		if (send(c_socket, (char*) &num, sizeof(num), 0) != sizeof(num)) {
			ErrorHandler("send() fallita.\n");
			break;
		}

		memset(buffer, 0, BUFFERSIZE);
		if (RecvAll(c_socket, buffer, BUFFERSIZE) <= 0) {
			ErrorHandler("Connessione chiusa dal server.\n");
			break;
		}

		if (strcmp(buffer, "QUIT") == 0) {
			printf("%s\n", buffer);
			break;
		}
		printf("Risultato: %s\n", buffer);
	}

	// chiusura della connessione
	closesocket(c_socket);
	ClearWinSock();
	printf("Client terminato.\n");
	return 0;
}
