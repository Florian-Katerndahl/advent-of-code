#include <stdio.h>
#include <stdlib.h>

#define LINE_LENGTH 5

struct node {
    int value;
    int count;
    struct node *next;
};

struct node *new_node(void)
{
    struct node *new = calloc(1, sizeof(struct node));

    return new;
}

void insert_id(struct node *head, int id)
{
    struct node *ptr = head;
    while (ptr->next != NULL) {
        if (ptr->value == id) {
            ptr->count++;
            return;
        }
        ptr = ptr->next;
    }

    ptr->next = new_node();
    ptr->value = id;
    ptr->count = 1;

    return;
}

void print_list(const struct node *head)
{
    while (head->next != NULL) {
        printf("Id %d occurs %d times\n", head->value, head->count);
        head = head->next;
    }
    return;
}

void find_three_smallest(struct node *head, struct node target[3])
{
    while (head->next != NULL) {
        if (target[2].count == 0 || head->count < target[2].count) {
            target[0] = target[1];
            target[1] = target[2];
            target[2] = *head;
        }
        else if (target[1].count == 0 || head->count < target[1].count) {
            target[0] = target[1];
            target[1] = *head;
        }
        else if (target[0].count == 0 || head->count < target[0].count)
            target[0] = *head;
        head = head->next;
    }
    return;
}

int main(int argc, char **argv)
{
    char line[LINE_LENGTH];
    struct node *head = new_node();

    if (head == NULL) {
        return 1;
    }

    FILE *f = fopen(argv[1], "rt");

    if (f == NULL) {
        return 1;
    }

    while (fgets(line, LINE_LENGTH, f) != NULL) {
        int val = atoi(line);
        insert_id(head, val);
    }

    struct node result[3] = {0};

    find_three_smallest(head, result);

    printf("Top 3: %d %d %d\n", result[2].value, result[1].value, result[0].value);
    printf("Result: %d\n", result[2].value * result[1].value * result[0].value);

    return 0;
}
