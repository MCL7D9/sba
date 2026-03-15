#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define offsetof(type, member) ((size_t)&((type *)0)->member)
#define container_of(ptr, type, member) ({ \
	const typeof(((type *)0)->member) *__mptr = (ptr); \
	(type *)((char *)__mptr - offsetof(type, member)); \
})
#define nodecontainer(ptr, type) container_of(ptr, type, listnode)

struct node {
	struct node *prev;
	struct node *next;
};

struct node *new_list(void)
{
	struct node *tmp;
	int eno;
	tmp = malloc(sizeof(*tmp));
	if (tmp == NULL) {
		eno = errno;
		goto MALLOCFAILURE;
	}
	tmp -> next = tmp;
	tmp -> prev = tmp;
	return tmp;
MALLOCFAILURE:
	printf("Allocation of data has failed\n ERRNO: %d: %s", eno, strerrno(eno));
	return NULL;
}

void del_node(struct node *inp)
{
	inp -> prev -> next = inp -> next;
	inp -> next -> prev = inp -> prev;
	free(inp);
}






























