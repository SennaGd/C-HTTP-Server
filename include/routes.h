#ifndef ROUTES_H
#define ROUTES_H

typedef struct {
	char *name;
	char *path;
} ROUTE;


typedef struct ROUTECONTAINER_S ROUTECONTAINER;

extern ROUTE route_info;
extern ROUTE route_home;

#endif
