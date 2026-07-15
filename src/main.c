#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>

/* INFO: Raise 2 to the x-th power. */
int64_t pow2(int x) {
  return 1 << x;
}

/* INFO: Raise 16 to the x-th power. */
int64_t pow16(int x) {
  return 1 << (4 * x);
}

/* INFO: Returns a non-zero value on failure. 
         Converts a hexadecimal digit to a decimal digit. */
int get_dec_digit(char input) {
  int ch = toupper(input);
  switch (ch) {
    case 'A': return 10; 
    case 'B': return 11;
    case 'C': return 12;
    case 'D': return 13;
    case 'E': return 14;
    case 'F': return 15;
    default: {
      fprintf(stderr, "Detected an invalid hexadecimal digit: %c", input);
      return EXIT_FAILURE;
    }
  }
  return EXIT_SUCCESS;
} 

/* INFO: Returns a non-zero value on failure.
         Converts a decimal digit to a hexadecimal digit. */
char get_hex_digit(int input) {
  input = abs(input);
  if (input >= 0 && input < 10) return input + 48; 
  switch (input) {
    case 10: return 'A';
    case 11: return 'B';
    case 12: return 'C';
    case 13: return 'D';
    case 14: return 'E';
    case 15: return 'F';
    default: {
      fprintf(stderr, "The given digit cannot be converted to hexadecimal notation: %d", input);
      return EXIT_FAILURE;
    }
  }
  return EXIT_SUCCESS;
}

/* INFO: Returns a non-zero value on failure.
         Converts a hexadecimal string to a decimal integer. */
int hex_to_dec(char *input, int *output) {
  *output = 0;
  int len = strlen(input);
  for (int i = 0; i < len; i++) {
    if (i <= 1) continue;
    if (!isdigit(input[i])) {
      int digit = get_dec_digit(input[i]);
      *output += (digit * pow16(len - i - 1));
    } else {
      char ch = input[i];
      int digit = atoi(&ch);
      *output += (digit * pow16(len - i - 1));
    }
  }
  if (input[0] == '-') *output = *output * -1;
  return EXIT_SUCCESS;
}

/* INFO: Returns a non-zero value on failure.
         Converts a decimal integer to a hexadecimal string. */
int dec_to_hex(int input, char *output) {
  int quotient = input;
  int idx, len;
  int delim = 1;

  if (input < 0)
    delim = 2;

  if (input < pow16(4)) {
    len = 6;
  } else if (input < pow16(8)) {
    len = 10;
  } else {
    fprintf(stderr, "The value is too large to be converted!\n");
    return EXIT_FAILURE;
  }
  idx = len - 1;

  while (quotient != 0) {
    char ch = get_hex_digit(quotient % 16);
    output[idx] = ch;
    quotient = quotient / 16;
    idx--;
  }
  for (int i = idx; i > delim; i--) output[i] = '0';
  output[delim] = 'x';
  output[delim-1] = '0';
  if (delim == 2)
    output[delim-2] = '-';

  return EXIT_SUCCESS;
}

/* INFO: Returns 0 if the string is in decimal format.
         Returns 1 if the string is in hexadecimal format.
         Returns 2 if the string matches neither case. */
int check_hex(char *str) {
  if (strstr(str, "0x") != NULL) return 1;

  for (size_t i = 0; i < strlen(str); i++) {
    if (i == 0 && str[i] == '-') continue;
    if (!isdigit(str[i])) return 2;
  }

  return 0;
}

int main(int argc, char **argv) {
  char str[64];
  if (argc != 2) {
    fgets(str, sizeof(str), stdin);
  } else {
    strcpy(str, argv[1]);
  }
  str[strcspn(str, "\n")] = 0;

  int res = check_hex(str);
  switch (res) {
    case 0: { 
      char hex[64] = {0};
      if (dec_to_hex(atoi(str), hex) != 0) {
        fprintf(stderr, "Could not convert to hexadecimal format!\n");
        return EXIT_FAILURE;
      }
      printf("%s\n", hex);
      break;
    }
    case 1: {
      int dec;
      if (hex_to_dec(str, &dec) != 0) {
        fprintf(stderr, "Could not convert to decimal format!\n");
        return EXIT_FAILURE;
      }
      printf("%d\n", dec);
      break;
    }
    case 2: {
      fprintf(stderr, "Could not recognize the number format used in the argument!\n");
      return EXIT_FAILURE;
    }
    default: {
      fprintf(stderr, "Could not recognize the received return value!\n");
      break;
    }
  }
   
  return EXIT_SUCCESS;
}
