#include "server.h"
#include "file_parser.h"
#include <stdlib.h>

int main(int argc, char *argv[]) 
{
	read_file();

	// if args given parse to int > use as port
	if (argc > 1) {
		int n = atoi(argv[1]);
		create_server(n);
	} else {
		// default port
		create_server(6942); // haha 69420
	}

	return 0;
}

