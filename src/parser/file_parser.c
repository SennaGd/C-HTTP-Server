#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

void read_file(int fd, char* request_path) {
	FILE *fptr = NULL;	
	
	char filepath[256];
	strcpy(filepath, "html");
	printf("REQUEST_PATH: %s\n", request_path);
	// concatenate "html" followed by the filename/path
	strcat(filepath, request_path);
	printf("FILEPATH: %s\n", filepath);


	if (strcmp(request_path,"/") == 0) {
		printf("%s\n",request_path);
		strcpy(filepath, "html/index.html");
	}
	
	printf("Reading file: %s\n", filepath);

	fptr = fopen(filepath, "r");
	if (fptr == NULL) {
		printf("error reading file");
		return; // return if failed to read
	}
	// fetching filetype -> for declaring MIME type	


	// parse file contents
	char file_buf[256];
	while(fgets(file_buf, 256, fptr)) {
		if (strlen(file_buf) <= 2) {
			break;
		} 
		if(send(fd, file_buf, strlen(file_buf), 0)) {
			printf("%s\n", file_buf);
		};
	}

	fclose(fptr);

	return;
}
