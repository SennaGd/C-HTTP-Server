#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

void read_file(int fd, char* request_path) {
	FILE *fptr = NULL;	
	
	char filepath[256] = "html";
	
	// concatenate "html" followed by the filename/path
	strcat(filepath, request_path);
	
	fptr = fopen("html/index.html", "r");
	if (fptr == NULL) {
		printf("error reading file");
		return; // return if failed to read
	}
	
	// parse file contents
	char file_buf[256];
	while(fgets(file_buf, 256, fptr)) {
		send(fd, file_buf, strlen(file_buf), 0);
	}

	fclose(fptr);

	return;
}
