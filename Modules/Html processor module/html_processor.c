#include <stdlib.h>
#include <string.h>
#include "html_processor.h"

#define MARKER_PREFIX "<!--"
#define MARKER_START_SUFFIX "_start-->"
#define MARKER_END_SUFFIX "_end-->"

FILE *get_file(char *fileName, char *mode){
    FILE *fileHandle = fopen(fileName, mode);
    if(fileHandle == NULL){
        printf("Error! Could not open the file.\n");
        return NULL;
    }
    return fileHandle;
}

long get_file_content(FILE *fileHandle, char **content){
    fseek(fileHandle, 0, SEEK_END);
    long fileSize = ftell(fileHandle);
    if(fileSize  < 0){
        return -1;
    }
    fseek(fileHandle, 0, SEEK_SET);

    char *temp = malloc(fileSize + 1);
    if(temp == NULL){
        printf("Error allocating memory!\n");
        return -1;
    }

    *content = temp;

    if(fread(*content, 1, (size_t)fileSize, fileHandle) != (size_t)fileSize){
        printf("Error reading the file!\n");
        free(*content);
        *content = NULL;
        return -1;
    }

    (*content)[fileSize] = '\0';

    return fileSize;
}

int search_markers(char *content, const char *marker, char **markerStartPos, char **markerEndPos){
    char *temp = malloc(strlen(MARKER_PREFIX) + strlen(marker) + strlen(MARKER_START_SUFFIX) + 1);
    if(temp == NULL){
        printf("Error allocating memory!\n");
        return -1;
    }
    char *markerStart = temp;
    strcpy(markerStart, MARKER_PREFIX);
    strcat(markerStart, marker);
    strcat(markerStart, MARKER_START_SUFFIX);

    temp = malloc(strlen(MARKER_PREFIX) + strlen(marker) + strlen(MARKER_END_SUFFIX) + 1);
    if(temp == NULL){
        printf("Error allocating memory!\n");
        free(markerStart);
        return -1;
    }
    char *markerEnd = temp;
    strcpy(markerEnd, MARKER_PREFIX);
    strcat(markerEnd, marker);
    strcat(markerEnd, MARKER_END_SUFFIX);

    *markerStartPos = strstr(content, markerStart);
    if(*markerStartPos == NULL){
        printf("Error finding the start marker! %s\n", marker);
        free(markerStart);
        free(markerEnd);
        return -1;
    }
    *markerEndPos = strstr(*markerStartPos, markerEnd);
    if(*markerEndPos == NULL){
        printf("Error finding the end marker! %s\n", marker);
        free(markerStart);
        free(markerEnd);
        return -1;
    }
    *markerStartPos += strlen(markerStart);
    free(markerStart);
    free(markerEnd);
    return 1;
}

int replace_section(char **content, const char *marker, const char *newContent){
    char *markerStartPos = NULL, *markerEndPos = NULL;
    if(search_markers(*content, marker, &markerStartPos, &markerEndPos) != 1){
        return -1;
    }

    size_t newContentLen = strlen(newContent);
    size_t oldContentLen = markerEndPos - markerStartPos;
    size_t contentBeforeLen = markerStartPos - *content;
    size_t contentAfterLen = strlen(markerEndPos);

    char *temp = malloc(contentBeforeLen + newContentLen + contentAfterLen + 1);
    if(temp == NULL){
        printf("Error allocating memory!\n");
        return -1;
    }
    memcpy(temp, *content, contentBeforeLen);
    memcpy(temp + contentBeforeLen, newContent, newContentLen);
    memcpy(temp + contentBeforeLen + newContentLen, *content + contentBeforeLen + oldContentLen, contentAfterLen + 1);
    free(*content);
    *content = temp;

    return 1;
}

int get_section(char **content, const char *marker, char **newContent){
    char *markerStartPos = NULL, *markerEndPos = NULL;
    if(search_markers(*content, marker, &markerStartPos, &markerEndPos) != 1){
        return -1;
    }


    size_t contentLen = markerEndPos - markerStartPos;


    char *temp = malloc(contentLen + 1);
    if(temp == NULL){
        printf("Error allocating memory!\n");
        return -1;
    }
    memcpy(temp, markerStartPos, contentLen);
    *newContent = temp;
    (*newContent)[contentLen] = '\0';
    return 1;
}
