#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdbool.h>

bool file_exists (char *filename) {
  struct stat   buffer;   
  return (stat (filename, &buffer) == 0);
}

// fetching filetype -> for declaring MIME type	
int get_filetype(char *out, size_t out_size, char filepath[256]) {
	const char *dot = strchr(filepath, '.');
	if (dot != NULL) {
		snprintf(out, out_size, "%s", dot+1);
		return 0;
	}
	// error
	return 1;
}


void read_file(int fd, char* request_path) {
	printf("-----------------------------------------------------------\n\n");
	FILE *fptr = NULL;
	
	char filepath[256] = "html-src";	// insert source code folder 
	char filetype[128];					// filetype 


	// fetching filetype -> for declaring media types (MIME type) type	

	switch (strlen(request_path)) {
		case 1:
			// check if request_path is equal to "/" 
			// - assign filepath to index.html
			printf("case: 1\n");			
			if (strcmp(request_path, "/") == 0) {
				strcpy(filepath, "html-src/index.html"); 
				strcpy(filetype, "html");
			}	


			break;

		default: 
			// default to pages folder when request_path is longer than 1
			// concatenate "html-src" followed by the filename/path
			
			// append /pages if file doesnt exist
			if (!file_exists(filepath)) {
				strcat(filepath, "/pages");
			}						

			strcat(filepath, request_path);	// append request_path | filename 
			int res = get_filetype(filetype, sizeof(filetype), filepath);
			printf("res %d:%s\n", res, filetype);
			// strcat(filepath, ".");
			// strcat(filepath, filetype);
			printf("filepath %s\n", filepath);
			break;
	}
	
	printf("Reading file: %s of type: %s\n", filepath, filetype);

	fptr = fopen(filepath, "r");
	if (fptr == NULL) {
		printf("error reading file: %s\n", filepath);
		return; // return if failed to read
	}


	// copy from start_idx -> end_idx to get filetype!
	//strncpy(filetype, filepath + strlen(filepath)-idx, strlen(filepath));
	
	//	printf("filetype: %s\n", filetype);

	// sending MIME type
	char buf [256];

	// html
	if ( strcmp(filetype, "html") == 0 ) {
		strcpy(buf, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");
	} 
	// css
	else if ( strcmp(filetype, "css") == 0) {
		strcpy(buf, "HTTP/1.1 200 Ok\r\nContent-Type: text/css\r\n\r\n");
	} 
	// javascript
	else if ( strcmp(filetype, "js") == 0) {
		printf("js media type\n");
		strcpy(buf, "HTTP/1.1 200 OK\r\nContent-Type: text/javascript\r\n\r\n");
	}
	printf("media type: %s\n", buf);
	send(fd, buf, strlen(buf),0); // <------ sizeof is bad
	// send(fd, buf, strlen(buf),0); // <------ sizeof is bad
	//				 ^^^^^^ -> the length of the text
	// send(fd, buf, sizeof(buf),0); // <------ sizeof is bad
	//				 ^^^^^^ -> 256 characters

	char file_buf[256];
	// parse file contents
	ssize_t bytes_read;
	while(fgets(file_buf, sizeof(file_buf), fptr)) {
		send(fd, file_buf, strlen(file_buf), 0);
	}

	fclose(fptr);
	printf("-----------------------------------------------------------\n\n");

	return;
}


