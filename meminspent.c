#include<stdio.h>



void print_bytes(unsigned char *data, int length) {
	unsigned char *p = data;
    unsigned char *end = data + length;
    int index = 0;


    printf("index  Address     Hex   Decimal\n");
    printf("------  ----------- ---- -------\n");

    while (p < end) {
		printf("%-5d  %p 0x%02x  %d\n", index, (void *)p, *p, *p);
        p++;
			index++;
    }
}

    unsigned char *find_byte(unsigned char *data, int length,
                             unsigned char value) {
		unsigned char *p = data;
        unsigned char *end = data + length;

        while (p < end) {

          if (*p == value) {
			  p++;
          }
        }return NULL;
    }

    int count_byte(unsigned char *data, int length, unsigned char value) {
		unsigned char *p = data;
        unsigned char *end = data + length;
        int count = 0;

        while (p < end) {

          if (*p == value) {
			  count++;
          }
		  p++;
        }
		return count;
    }
    void find_min_max(unsigned char *data, int length, unsigned char *min_out,
                      unsigned char *max_out) {
		unsigned char *p = data;
        unsigned char *end = data + length;

        /*start with the first byte */
        *min_out = *data;
        *max_out = *data;

        while (p < end) {

          if (*p < *min_out) {
			  *min_out = *p;
          }
          if (*p > *max_out) {
			  *max_out = *p;
          }
		  p++;
        }
	}
        int main(void) {
			unsigned char data[] = {72, 101, 108, 108, 111, 0, 65, 255,
                            16, 65, 127, 128, 65, 1, 254, 0};

            unsigned char target = 65;
            int length = sizeof(data);

            unsigned char *found;
            unsigned char min, max;

            print_bytes(data, length);

            printf("\nTotal bytes: %d\n", length);
            if (found == NULL) {
				printf("Byte %d was not found.\n", target);
            } else {

				printf("Byte %d first found at index %d (address %p).\n", target, (int)(found - data), (void *)found);
            }
			printf("Byte %d appears %d time(s).\n", target, count_byte(data, length, target));

            find_min_max(data, length, &min, &max);
            printf("Minimun byte: %d\n", min);
            printf("Maximum byte: %d\n", max);

            return 0;
			
        }
