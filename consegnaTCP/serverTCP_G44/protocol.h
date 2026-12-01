#ifndef PROTOCOL_H_
#define PROTOCOL_H_

#define PROTOPORT 60000   // porta di default del server
#define QLEN 5            // dimensione della coda di attesa
#define BUFFERSIZE 64     // dimensione delle stringhe inviate dal server

// i tre operandi inviati dal client al server
typedef struct {
	int n1;
	int n2;
	int n3;
} operandi;

#endif /* PROTOCOL_H_ */
