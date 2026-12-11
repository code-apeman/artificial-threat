#include "../includes.h"
#include "../error.h"
#include "../textcolors.h"
#include <stdlib.h>

void handle_deprecation(const char* function_name){
    fprintf(stderr, "%s%sDEPRECATION WARNING%s: Function %s%s%s%s is deprecated.\n",
			ANSI_COLOR_YELLOW,
			ANSI_BOLD,
			// WARNING
			ANSI_RESET,
			// : Function
			ANSI_BOLD,
			ANSI_COLOR_BRIGHT_WHITE,
			function_name,
			ANSI_RESET);
}

void warning(const char* warning, const char* function_name){
    fprintf(stderr, "%s%sWARNING%s: %s%s%s%s (at %s%s%s%s).\n",
			ANSI_COLOR_YELLOW,
			ANSI_BOLD,
			// WARNING
			ANSI_RESET,
			// :
			ANSI_BOLD,
			ANSI_COLOR_BRIGHT_WHITE,
			warning,
			ANSI_RESET,
			// at
			ANSI_BOLD,
			ANSI_COLOR_BRIGHT_WHITE,
			function_name,
			ANSI_RESET);
}

void handle_load_error(const char* error, const char* function_name){
    fprintf(stderr, "%s%sLOAD ERROR%s: %s%s%s%s at %s%s%s%s.\n",
			ANSI_COLOR_BRIGHT_RED,
			ANSI_BOLD,
			// ERROR
			ANSI_RESET,
			// :
			ANSI_BOLD,
			ANSI_COLOR_BRIGHT_WHITE,
			error,
			ANSI_RESET,
			// at
			ANSI_BOLD,
			ANSI_COLOR_BRIGHT_WHITE,
			function_name,
			ANSI_RESET);
}

void handle_init_error(const char* error, const char* function_name){
    fprintf(stderr, "%s%sINITIALIZATION ERROR%s: %s%s%s%s at %s%s%s%s.\n",
			ANSI_COLOR_BRIGHT_RED,
			ANSI_BOLD,
			// ERROR
			ANSI_RESET,
			// :
			ANSI_BOLD,
			ANSI_COLOR_BRIGHT_WHITE,
			error,
			ANSI_RESET,
			// at
			ANSI_BOLD,
			ANSI_COLOR_BRIGHT_WHITE,
			function_name,
			ANSI_RESET);
	exit(-1);
}

void handle_init_failure(const char* function_name){
   handle_init_error("A horrible error has occured...", function_name); 
}
