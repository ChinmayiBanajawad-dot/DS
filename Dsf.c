#include <stdio.h> 
#include <stdlib.h>

typedef struct {
float *data;  /* dynamic array of river levels (m) */ 
int top;   /* index of latest reading, -1 if empty */ 
int capacity;  /* allocated slots */
int reallocs;  /* number of times the array grew */
} Stack;

void init(Stack *s, int capacity) {
s->data = (float *)malloc(capacity * sizeof(float)); if (s->data == NULL) {
printf("Memory allocation failed\n");
 exit(1);
}
s->top = -1;
s->capacity = capacity; s->reallocs = 0;
}

/* Double the capacity when the stack is full */ 
void grow(Stack *s) {
int newCapacity = s->capacity * 2;
float *temp = (float *)realloc(s->data, newCapacity * sizeof(float));
if (temp == NULL) {
printf("Memory reallocation failed\n"); free(s->data);
exit(1);
}
printf(" Stack full: capacity %d -> %d\n", s->capacity, newCapacity); 
s->data = temp;
s->capacity = newCapacity; s->reallocs++;
}

void push(Stack *s, float level) { if (s->top == s->capacity - 1)
grow(s);
s->data[++s->top] = level;
printf("Push %2d: %.1f m (size = %2d, capacity = %2d)\n", s->top + 1, level, s->top + 1, s->capacity);
}

int pop(Stack *s, float *level) { if (s->top == -1)
return 0;	/* underflow */
*level = s->data[s->top--]; return 1;
}

int peek(const Stack *s, float *level) { if (s->top == -1)
return 0;
*level = s->data[s->top]; return 1;
}
 
/* Count reallocations and final capacity for a growth policy */ 
void simulate(int pushes, int doubling) {
int capacity = 2, reallocs = 0, copies = 0, size; 
for (size = 0; size < pushes; size++) {
if (size == capacity) { copies += size;
capacity = doubling ? capacity * 2 : capacity + 2; reallocs++;
}
}
printf("%-12s %6d %9d %9d %7d %7d\n", doubling ? "Doubling" : "Increment 2",
pushes, reallocs, capacity, capacity - pushes, copies);
}

int main(void) {
float readings[20] = {2.1, 2.3, 2.4, 2.6, 2.9, 3.1, 3.4, 3.6, 3.9, 4.2,
4.5, 4.7, 5.0, 5.2, 5.5, 5.8, 6.0, 6.3, 6.5, 6.8};
Stack s; float level; int i;

init(&s, 2);
printf("Initial capacity = %d\n\n", s.capacity);

for (i = 0; i < 20; i++) push(&s, readings[i]);

printf("\nReallocations = %d, Final capacity = %d, Unused slots = %d\n", s.reallocs, s.capacity, s.capacity - (s.top + 1));

if (peek(&s, &level))
printf("\nLatest reading (peek): %.1f m\n", level);

printf("Examining the 5 latest readings:\n"); 
for (i = 0; i < 5 && pop(&s, &level); i++)
printf(" Popped %.1f m\n", level);

printf("\nComparison (initial capacity = 2)\n"); 
printf("%-12s %6s %9s %9s %7s %7s\n",
"Policy", "Pushes", "Reallocs", "Capacity", "Wasted", "Copies"); 
simulate(20, 1);
simulate(20, 0);
simulate(1000, 1);
simulate(1000, 0);

free(s.data); return 0;
}
