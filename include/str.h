#ifndef STR_H
#define STR_H

#include "../include/int.h"
#include "../include/def.h"

/* Get string length */
static inline size_t strlen(const char *str)
{
    size_t len = 0;
    while (str[len]) {
        len++;
    }
    return len;
}

/* Copy string from src to dst */
static inline char *strcpy(char *dst, const char *src)
{
    char *d = dst;
    while (*src) {
        *d++ = *src++;
    }
    *d = '\0';
    return dst;
}

/* Copy at most n characters from src to dst */
static inline char *strncpy(char *dst, const char *src, size_t n)
{
    char *d = dst;
    while (n-- && *src) {
        *d++ = *src++;
    }
    while (n--) {
        *d++ = '\0';
    }
    return dst;
}

/* Concatenate src to dst */
static inline char *strcat(char *dst, const char *src)
{
    char *d = dst;
    while (*d) {
        d++;
    }
    while (*src) {
        *d++ = *src++;
    }
    *d = '\0';
    return dst;
}

/* Concatenate at most n characters from src to dst */
static inline char *strncat(char *dst, const char *src, size_t n)
{
    char *d = dst;
    while (*d) {
        d++;
    }
    while (n-- && *src) {
        *d++ = *src++;
    }
    *d = '\0';
    return dst;
}

/* Compare two strings */
static inline int strcmp(const char *str1, const char *str2)
{
    while (*str1 && *str2) {
        if (*str1 != *str2) {
            return *str1 - *str2;
        }
        str1++;
        str2++;
    }
    return *str1 - *str2;
}

/* Compare at most n characters */
static inline int strncmp(const char *str1, const char *str2, size_t n)
{
    while (n-- && *str1 && *str2) {
        if (*str1 != *str2) {
            return *str1 - *str2;
        }
        str1++;
        str2++;
    }
    if (n == 0) return 0;
    return *str1 - *str2;
}

/* Find first occurrence of character in string */
static inline char *strchr(const char *str, int c)
{
    while (*str) {
        if (*str == (char)c) {
            return (char *)str;
        }
        str++;
    }
    if ((char)c == '\0') {
        return (char *)str;
    }
    return NULL;
}

/* Find last occurrence of character in string */
static inline char *strrchr(const char *str, int c)
{
    char *last = NULL;
    while (*str) {
        if (*str == (char)c) {
            last = (char *)str;
        }
        str++;
    }
    if ((char)c == '\0') {
        return (char *)str;
    }
    return last;
}

/* Find first occurrence of substring in string */
static inline char *strstr(const char *haystack, const char *needle)
{
    size_t needle_len = strlen(needle);
    
    while (*haystack) {
        if (*haystack == *needle) {
            if (strncmp(haystack, needle, needle_len) == 0) {
                return (char *)haystack;
            }
        }
        haystack++;
    }
    return NULL;
}

/* Find first occurrence of any character from set in string */
static inline char *strpbrk(const char *str, const char *charset)
{
    while (*str) {
        const char *c = charset;
        while (*c) {
            if (*str == *c) {
                return (char *)str;
            }
            c++;
        }
        str++;
    }
    return NULL;
}

/* Get length of prefix consisting of only characters in charset */
static inline size_t strspn(const char *str, const char *charset)
{
    size_t count = 0;
    while (*str) {
        int found = 0;
        const char *c = charset;
        while (*c) {
            if (*str == *c) {
                found = 1;
                break;
            }
            c++;
        }
        if (!found) break;
        count++;
        str++;
    }
    return count;
}

/* Get length of prefix consisting of characters not in charset */
static inline size_t strcspn(const char *str, const char *charset)
{
    size_t count = 0;
    while (*str) {
        const char *c = charset;
        while (*c) {
            if (*str == *c) {
                return count;
            }
            c++;
        }
        count++;
        str++;
    }
    return count;
}

/* Reverse a string in place */
static inline void strrev(char *str)
{
    size_t len = strlen(str);
    for (size_t i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

/* Convert string to integer */
static inline int atoi(const char *str)
{
    int result = 0;
    int sign = 1;
    
    while (*str == ' ' || *str == '\t') {
        str++;
    }
    
    if (*str == '-') {
        sign = -1;
        str++;
    } else if (*str == '+') {
        str++;
    }
    
    while (*str >= '0' && *str <= '9') {
        result = result * 10 + (*str - '0');
        str++;
    }
    
    return result * sign;
}

/* Convert string to long */
static inline long atol(const char *str)
{
    return (long)atoi(str);
}

/* Convert integer to string */
static inline char *itoa(int value, char *str, int radix)
{
    if (radix < 2 || radix > 36) {
        *str = '\0';
        return str;
    }
    
    char *ptr = str;
    int is_negative = 0;
    
    if (value < 0 && radix == 10) {
        is_negative = 1;
        value = -value;
    }
    
    char temp[33];
    int temp_idx = 0;
    
    if (value == 0) {
        temp[temp_idx++] = '0';
    } else {
        while (value > 0) {
            int digit = value % radix;
            temp[temp_idx++] = (digit < 10) ? ('0' + digit) : ('a' + digit - 10);
            value /= radix;
        }
    }
    
    if (is_negative) {
        *ptr++ = '-';
    }
    
    while (temp_idx > 0) {
        *ptr++ = temp[--temp_idx];
    }
    
    *ptr = '\0';
    return str;
}

/* Convert long to string */
static inline char *ltoa(long value, char *str, int radix)
{
    return itoa((int)value, str, radix);
}

/* Convert hex string to integer */
static inline uint32_t strtohex(const char *str)
{
    uint32_t result = 0;
    
    while (*str) {
        char c = *str;
        int digit = 0;
        
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'a' && c <= 'f') {
            digit = c - 'a' + 10;
        } else if (c >= 'A' && c <= 'F') {
            digit = c - 'A' + 10;
        } else {
            break;
        }
        
        result = (result << 4) | digit;
        str++;
    }
    
    return result;
}

/* Convert string to uppercase */
static inline void strupper(char *str)
{
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str -= 32;
        }
        str++;
    }
}

/* Convert string to lowercase */
static inline void strlower(char *str)
{
    while (*str) {
        if (*str >= 'A' && *str <= 'Z') {
            *str += 32;
        }
        str++;
    }
}

/* Trim whitespace from left */
static inline char *strtriml(char *str)
{
    while (*str == ' ' || *str == '\t' || *str == '\n' || *str == '\r') {
        str++;
    }
    return str;
}

/* Trim whitespace from right */
static inline void strtrimr(char *str)
{
    char *end = str + strlen(str) - 1;
    while (end >= str && (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')) {
        *end-- = '\0';
    }
}

#endif