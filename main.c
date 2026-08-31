#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <openssl/ssl.h>
#include <openssl/err.h>


#define BUFFER_SIZE 4096

int main(void){
	SSL_CTX *ctx;
	SSL *ssl;

	SSL_library_init();
	SSL_load_error_strings();
	OpenSSL_add_all_algorithms();
	const SSL_METHOD *method = TLS_client_method();
	ctx = SSL_CTX_new(method);

	int client_fd;
	char buffer[BUFFER_SIZE];
	struct addrinfo hints, *res;
	int sockfd;
	memset(&hints, 0, sizeof(hints));
	hints.ai_family=AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	getaddrinfo("geminiprotocol.net", "1965", &hints, &res);
	sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
	printf("connecting\n");
	connect(sockfd, res->ai_addr, res->ai_addrlen);
	printf("connected!\n");
	

	ssl = SSL_new(ctx);
	SSL_set_fd(ssl, sockfd);
	
	if(SSL_connect(ssl)<=0) {
		ERR_print_errors_fp(stderr);
		SSL_free(ssl);
		SSL_CTX_free(ctx);
		return 1;
	}

	const char *request = "gemini://geminiprotocol.net/\r\n";

	SSL_write(ssl, request, strlen(request));
	int bytes;
	while((bytes = SSL_read(ssl, buffer, BUFFER_SIZE-1))> 0){
		buffer[bytes]='\0';
		printf("%s", buffer);
	}
	SSL_shutdown(ssl);
	SSL_free(ssl);
	SSL_CTX_free(ctx);
	return 0;
}
