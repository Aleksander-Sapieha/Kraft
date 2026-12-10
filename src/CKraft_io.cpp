// Include the header file
#include "Ckraft_io.hpp"

// Defined in Assembly. 
// this function prints a single character
extern void kraft::kraft_write_char(char c);

// This function prints a string
void kraft::kraft_print(const char *str) {
    while(*str) {
        kraft::kraft_write_char(*str++);
    }

}

// This function prints a string
void kraft::kraft_write(const char *str){
    kraft::kraft_print(str);
}