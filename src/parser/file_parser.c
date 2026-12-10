#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

void read_file(int fd, char* request_path) {
	FILE *fptr = NULL;	
	
	char filepath[256];
	bool f_dot = false; 
	strcpy(filepath, "html");

	// concatenate "html" followed by the filename/path
	strcat(filepath, request_path);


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
	int idx = 0; // index for typelength
	for (int i = 0; i < strlen(filepath)-1; i++) {
		if (filepath[i] == '.' || f_dot) {
			f_dot = true;	
			idx++;
		}
	}

	char filetype[idx]; 

	// copy from start_idx -> end_idx to get filetype!
	strncpy(filetype, filepath + strlen(filepath)-idx, strlen(filepath));
	printf("%s\n", filetype);	
	

	// sending MIME type
	char buf [256];
	if ( strcmp(filetype, "html") == 0 ) {
		strcpy(buf, "\r\nContent-Type: text/html\r\n\r\n");

	} else if ( strcmp(filetype, "css") == 0) {
		strcpy(buf, "\r\nContent-Type: text/css\r\n");
	}
	send(fd, buf, sizeof(buf),0);

	char file_buf[256];
	// parse file contents
	while(fgets(file_buf, 256, fptr)) {
		if (strlen(file_buf) <= 2) {
			break;
		} 
		send(fd, file_buf, strlen(file_buf), 0);
	}

	fclose(fptr);

	return;
}
