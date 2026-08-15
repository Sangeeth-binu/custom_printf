#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>

void fire(char *ember, ...);

void int_to_string(int value);
unsigned int reverse(unsigned int value);
unsigned int give_me_length(char *ch);
int print_str(char *ch);

int main(void) {
  int value = 5;
  fire("number = ~d \n", value);
  return 0;
}

unsigned int reverse(unsigned int value) {

  unsigned int temp = 0;
  unsigned int i;
  while (value != 0) {
    i = value % 10;
    temp = ((temp * 10) + i);
    value /= 10;
  }
  return temp;
}

void int_to_string(int value) {
  unsigned i = 0;
  char buffer[33];
  buffer[0] = '\0';
  unsigned int temp;
  if (value < 0) {
    temp = -value;
    buffer[i++] = '-';
  } else {
    temp = value;
  }

  temp = reverse(temp);

  while (temp != 0) {
    buffer[i++] = '0' + temp % 10;
    temp /= 10;
  }

  if (value % 10 == 0)
    buffer[i++] = '0' + 0;

  buffer[i] = '\0';

  print_str(buffer);
}

unsigned int give_me_length(char *ch) {
  unsigned int i = 0;
  while (*ch++) {
    i++;
  }
  return i;
}

int print_str(char *ch) {
  int return_value;
  return_value = write(1, ch, give_me_length(ch));
  return return_value;
}

void fire(char *ember, ...) {
  va_list smoke;
  va_start(smoke, ember); // start fire

  while (*ember) {
    if (*ember == '~') {
      ember++;
      switch (*ember) {
      case 'd':
        int_to_string(va_arg(smoke, int));
        break;
      default:
        break;
      }
      ember++;
    }
    write(1, ember, 1);
    ember++;
  }

  va_end(smoke); // estinguish
}
