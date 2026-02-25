#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#ifdef _WIN32
#include <io.h>
#define write _write
#else
#include <unistd.h>
#endif


/**
 * Write a single character to stdout.
 * Returns the number of bytes written (always 1 on success).
 */
int my_putchar(char c){
    return write(1,&c,sizeof(char));
}

/**
 * Write a string to stdout.
 * If the string is NULL, prints "(null)".
 * Returns the total number of bytes written.
 */
int my_putstring(char* s){
    if(s == NULL) return my_putstring("(null)");
    int bytes=0;
    while(*s) bytes+=my_putchar(*s++);
    return bytes;
}

/**
 * Print an integer in the given base (10, 16, 8).
 * Handles negative numbers for base 10.
 * Returns the number of bytes written.
 */
int my_putdigit(int i, int base){
    int bytes = 0;
    char buffer[12];
    int pos = 0;
    unsigned int value;

    if(i < 0 && base == 10){
        bytes += my_putchar('-');
        value = (unsigned int)(-(long long)i);
    } else {
        value = (unsigned int)i;
    }

    if(value == 0) return bytes + my_putchar('0');

    while(value > 0){
        if(base == 16 && value % (unsigned int)base > 9){
            buffer[pos++] = 'A' + (value % (unsigned int)base - 10);
        }
        else buffer[pos++] = '0' + (value % (unsigned int)base);
        value /= (unsigned int)base;
    }
    while(pos--) bytes += my_putchar(buffer[pos]);

    return bytes;
}

int my_putunsigned(unsigned int value, int base){
    int bytes = 0;
    char buffer[12];
    int pos = 0;

    if(value == 0) return my_putchar('0');

    while(value > 0){
        if(base == 16 && value % (unsigned int)base > 9){
            buffer[pos++] = 'A' + (value % (unsigned int)base - 10);
        }
        else buffer[pos++] = '0' + (value % (unsigned int)base);
        value /= (unsigned int)base;
    }

    while(pos--) bytes += my_putchar(buffer[pos]);
    return bytes;
}

/**
 * Print a pointer value in hexadecimal format (prefixed with "0x").
 * Returns the number of bytes written.
 */
int my_putpointer(void* p){
    static const char hex_digits[] = "0123456789abcdef";
    char outbuf[2 * sizeof(void*) + 1];
    int pos = 0;
    uintptr_t val = (uintptr_t)p;

    if (p == NULL) return my_putstring("0x0");

    while (val > 0) {
        outbuf[pos++] = hex_digits[val % 16];
        val /= 16;
    }
    outbuf[pos] = '\0';

    int bytes = my_putstring("0x");
    while (pos--) bytes += my_putchar(outbuf[pos]);
    return bytes;
}


/**
 * Custom printf implementation supporting:
 *   %c (char), %s (string), %d (signed int),
 *   %u (unsigned int), %x (hex), %o (octal), %p (pointer).
 * Returns the number of bytes written.
 */
int my_printf(const char* restrict format, ...)
{
    va_list list;
    int bytes = 0;
    va_start(list,format);
    while(*format != '\0'){
        if(*format == '%'){
            format++;
            switch(*format){
                case 'c':
                    bytes += my_putchar((char)va_arg(list,int));
                break;
                case 's':
                    bytes += my_putstring(va_arg(list,char*));
                break;
                case 'd':
                    bytes += my_putdigit(va_arg(list,int),10);
                break;
                case 'u':
                    bytes += my_putunsigned(va_arg(list,unsigned int),10);
                break;
                case 'x':
                    bytes += my_putunsigned(va_arg(list,unsigned int),16);
                break;
                case 'o':
                    bytes += my_putunsigned(va_arg(list,unsigned int),8);
                break;
                case 'p':
                    bytes += my_putpointer(va_arg(list,void*));
                break;
                default: my_putstring("##UNKNOWN!##");
            }
            format++;
        }
        else bytes += my_putchar(*format++);
    }
    va_end(list);
    return bytes;
}

int main(void){
    char* s = "hgeloo";
    char c = 'X';
    int d= 696969;
    void* p = s;
    my_printf("string = %s\n char = %c\n int = %d\n pointer = %p",s,c,d,p);
    return 0;
}