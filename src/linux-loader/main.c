#define _GNU_SOURCE
#include <dlfcn.h>
#include <libgen.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void __attribute__((visibility("default"))) *dlopen(const char *filename, int flags)
{
	typedef void *(*dlopen_t)(const char *filename, int flags);
	static dlopen_t func;

	if(!func)
		func = (dlopen_t)dlsym(RTLD_NEXT, "dlopen");

	static int replaced = 0;
	if(!replaced && filename && strstr(filename, "linuxsteamrt64/libserver.so"))
	{
		replaced = 1;

		char path[PATH_MAX];
		snprintf(path, sizeof(path), "%s", filename);
		char *game_path = dirname(dirname(dirname(path)));

		char newpath[PATH_MAX];
		snprintf(newpath, sizeof(newpath), "%s/addons/metamod/bin/linuxsteamrt64/libserver.so", game_path);

		if(access(newpath, F_OK) != 0)
		{
			fprintf(stderr, "Error: Metamod install not found at %s\n", newpath);
			abort();
		}

		printf("Redirecting dlopen of %s to %s\n", filename, newpath);
		return(func(newpath, flags));
	}
	return(func(filename, flags));
}