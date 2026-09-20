#include "routes.h"

// contains all defined routes
ROUTE route_info = { 
	.name = "info", 
	.path = "/info",
};

ROUTE route_home = { 
	.name = "home",
	.path = "/",
};


ROUTECONTAINER route_container = {
	route_home,
	route_info,
}
