#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <time.h>

void swap(void *a, void *b, size_t size)
{
	char *tmp = malloc(sizeof *tmp * size);
	int eno;
	if (tmp = NULL) {
		eno = errno;
		goto MALLOCFAILURE;
	}
	memcpy(tmp, b, size);
	memcpy(b, a, size);
	memcpy(a, tmp, size);
	free(tmp);
MALLOCFAILURE:
	printf("Allocation of Memory Failed. Errno: %d:%s\n", eno, strerror(eno));
}

void shuffle(void *arr, unsigned int length, size_t size)
{
	srand(time(NULL));
	arr = (char *)arr;
	for (unsigned int i = 0; i < length - 2; ++i) {
		int pos;
		pos = rand() % (length - i - 1) + i + 1;
		swap(arr + i * size, arr + pos * size, size);
	}
}

void quicksort(void *arr, unsigned int length, size_t size)
{

}

