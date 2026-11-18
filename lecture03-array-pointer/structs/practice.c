#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Linked list
typedef struct node{
    int value;
    struct node *nextnode;
} node;

node *create_node(int value){
    node *n = malloc(sizeof(*n));
    n->value = value;
    n->nextnode = NULL;
    return n;
}

void pushback(node **head, int value){
    node *n = create_node(value);
    if (*head==NULL){
        *head = n;
        return;
    }
    node *cur = *head;
    while (cur->nextnode != NULL)
    {
        cur = cur->nextnode;
    }
    cur->nextnode = n;
}

void pushfront(node **head, int value){
    node *n = malloc(sizeof(*n));
    n->nextnode = *head;
    n->value = value;
    *head = n;
}

bool insert(node** head, int position, int value){
    if (position == 0){
        pushfront(head, value);
        return true;
    }
    node *cur = *head;
    for (int i = 0; cur != NULL && i < position - 1; ++i){
        cur = cur->nextnode;
    }
    if (cur == NULL)
        return false;
    node *n = create_node(value);
    n->nextnode = cur->nextnode;
    cur->nextnode = n;
}

bool get(node*head, int index, int *value){
    for (int i = 0; head != NULL; i++){
        if (i == index){
            *value = head->value;
            return 1;
        }
        head = head->nextnode;
    }
    return 0;
}

void print_list(node *head){
    while (head != NULL){
        printf("%d -> ", head->value);
        head = head->nextnode;
    }
    printf("NULL\n");
}

// TODO
bool delete(){

}

// TODO
void free(){

}


int main(){
    node *head = NULL;
    for(int i = 0; i < 5; ++i){
        pushback(&head, i * 2);
    }
    print_list(head);

    pushfront(&head, 10);
    print_list(head);

    insert(&head, 3, 11) ? : printf("Fail insert: ");
    print_list(head);

    insert(&head, 0, 11) ? : printf("Fail insert: ");
    print_list(head);

    insert(&head, 10, 11) ? : printf("Fail insert: ");
    print_list(head);

    int v; 
    get(head, 7, &v) ? printf("Succes: ") : printf("Fail: ");
    printf("At %d value is %d\n", 7, v);
    v = 0; // reassign for visibility
    get(head, 8, &v) ? printf("Succes: ") : printf("Fail: ");
    printf("At %d value is %d\n", 8, v);

    return 0;
}