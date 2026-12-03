// Include the header file
#include "Ckraft_io.h"

// Defined in Assembly. 
// this function prints a single character
extern void kraft_write_char(char c);

// This function prints a string
void kraft_print(const char *str) {
    while(*str) {
        kraft_write_char(*str++);
    }

}

// This function prints a string
void kraft_write(const char *str){
    kraft_print(str);
}