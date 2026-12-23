#ifndef HTML_PROCESSOR_H
#define HTML_PROCESSOR_H

#include <stdio.h>

FILE *get_file(char *fileName, char *mode);
long get_file_content(FILE *fileHandle, char **content);
int search_markers(char *content, const char *marker, char **markerStartPos, char **markerEndPos);
int replace_section(char **content, const char *marker, const char *newContent);
int get_section(char **content, const char *marker, char **newContent);
#endif
