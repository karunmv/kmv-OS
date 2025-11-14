#include "sh.h"
#include <string.h>
#include <stdio.h>
#define MAX_INPUT_LEN 48

//Function Prototypes
int sh(void); 
void sh_getline(char *input);
int parse_words(char *str);

//Shell
int sh() 
{
	while(1){
		printf("usr@karunOS:~ $ "); // Print shell prompt

		char input[MAX_INPUT_LEN];
		sh_getline(input);
		
		if (strncmp(input, "echo ", 5) == 0) {
			printf("%s\n", input + 5); // Print characters after "echo "	
			printf("\r");
		}
		//printing number of words
		int count = parse_words(input);
		if(count!=0){
			printf("%d\r\n", count);
		}
	}

    //return 0;
}

//Code to get input
void sh_getline(char *input) 
{
    char c;
    int i = 0;

    while (1) {
        c = getchar();

        if (c == '\n' || c == '\r') {
            input[i] = '\0'; // Null terminate the string
            break;
        } else if (c == '\b') {
            if (i > 0) {
                i--;
                putchar('\b'); // Erase character on console
                putchar(' ');
                putchar('\b');
            }
        } else if (i < MAX_INPUT_LEN - 1) { 
            input[i++] = c;
            putchar(c); // Print character on console
        }
    }
    printf("\r\n");

}

//function that returns the number of words
int parse_words(char *str) 
{
    int count = 0;
    int isWord = 0; // Flag to track if we're inside a word

    // Iterate through the string
    while (*str) {
        // If current character is not a space and we're not inside a word already
        if (*str != ' ' && !isWord) {
            isWord = 1; // Set flag to indicate start of a new word
            count++;    // Increment word count
        }
        // If current character is a space, reset the flag
        else if (*str == ' ') {
            isWord = 0;
        }
        str++; // Move to the next character
    }
    return count;
}
