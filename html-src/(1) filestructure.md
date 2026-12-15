the base filestructure for the server will be:
- src/					// stores all code from website
	- index.html		// default page
	- style.css			// style for base page('s)
	- index.ts | .js	// preferred ".ts" for typesafety

	- pages/			// contains different pages 
		info.html		// localhost:port/info
		about.html		// localhost:port/about

	- utils/			// contains .ts / .js files 
		login.ts		// stores code for logging in  | can be anything
		register.ts		// ^^^^^^^^^^^ for registering |
