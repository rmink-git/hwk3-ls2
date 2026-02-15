#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/stat.h>
#include "ls2.h"

void modeOne(char path[], int level){
    if (opendir(path) != NULL){
        DIR *dirPoint = opendir(path);
        struct dirent *file;
        struct stat fileInfo;

        while ((file = readdir(dirPoint)) != NULL){
            if((strcmp(file->d_name, ".") == 0) || strcmp(file->d_name, "..") == 0){
                //if directory is "." or "..", skip
                continue;
            }

            //malloc space for our printout
            char *stringBuffer = malloc(strlen(path) + strlen(file->d_name) + 2);

            //fill stringBuffer with name of our next directory
            sprintf(stringBuffer, "%s/%s", path, file->d_name);

            if (stat(stringBuffer, &fileInfo) == 0){
                //if getting stats was successful, then...

                if (S_ISREG(fileInfo.st_mode)){
                    //this is a file - add it to the printout
                    for (int i = 0; i < level; i++){
                        printf("%s", INDENT);
                    }
                    printf("%s (%ld bytes)\n", file->d_name, fileInfo.st_size);
                }
                else if (S_ISDIR(fileInfo.st_mode)){
                    //this is a directory - add it to the printout, then recurse
                    for (int i = 0; i < level; i++){
                        printf("%s", INDENT);
                    }
                    printf("%s/ (directory)\n", file->d_name);

                    //recurse
                    modeOne(stringBuffer, (level + 1));

                    //free the malloc space
                    free(stringBuffer);
                }
                else{
                    //not a file or directory - skip
                    continue;
                }
            }
        }

        //close our directory
        closedir(dirPoint);
    }
}

int modeTwo(char path[], char exactMatch[], int level, stack_t *stack){
    int found = FALSE;
    
    if (opendir(path) != NULL){
        DIR *dirPoint = opendir(path);
        struct dirent *file;
        struct stat fileInfo;

        while ((file = readdir(dirPoint)) != NULL){
            if((strcmp(file->d_name, ".") == 0) || strcmp(file->d_name, "..") == 0){
                //if directory is "." or "..", skip
                continue;
            }

            //malloc space for our printout
            char *stringBuffer = malloc(strlen(path) + strlen(file->d_name) + 2);

            //fill stringBuffer with name of our next directory
            sprintf(stringBuffer, "%s/%s", path, file->d_name);

            if (stat(stringBuffer, &fileInfo) == 0){
                //if getting stats was successful, then...

                if (S_ISREG(fileInfo.st_mode)){
                    //this is a file

                    if (strcmp(file->d_name, exactMatch) == 0){
                        //if our file name matches the exact match pattern, then...

                        found = TRUE;

                        char *formatString = malloc(level*sizeof(INDENT));
                        formatString[0] = '\0';

                        for (int i = 0; i < level; i++){
                            //add required indentation
                            strcat(formatString, INDENT);
                        }

                        //store complete string and concatenate
                        char *stringPrintout = malloc(strlen(file->d_name) + 50);
                        sprintf(stringPrintout, "%s%s (%ld bytes)", formatString, file->d_name, fileInfo.st_size);
                        
                        //push finished string to stack
                        push(stack, stringPrintout);

                        free(formatString);
                        free(stringPrintout);
                    }
                }
                else if (S_ISDIR(fileInfo.st_mode)){
                    //this is a directory
                    int foundInDir = modeTwo(stringBuffer, exactMatch, (level + 1), stack);

                    if(foundInDir == TRUE){
                        //if exact match was found in this directory, then...
                        found = TRUE;

                        char *formatString = malloc(level*sizeof(INDENT));
                        formatString[0] = '\0';

                        for (int i = 0; i < level; i++){
                            //add required indentation
                            strcat(formatString, INDENT);
                        }

                        //store complete string and concatenate
                        char *stringPrintout = malloc(strlen(file->d_name) + 50);
                        sprintf(stringPrintout, "%s%s/ (directory)", formatString, file->d_name);
                        
                        //push finished string to stack
                        push(stack, stringPrintout);

                        free(formatString);
                        free(stringPrintout);
                    }    
                }
                else{
                    //not a file or directory - skip
                    continue;
                }
            }
        }

        //close our directory
        closedir(dirPoint);
    }

    return found;
}