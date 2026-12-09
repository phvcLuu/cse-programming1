// Lab 4 — Student management module: IMPLEMENTATION
// Task: implement the functions marked TODO. Run "make test" to check.
#include <stdlib.h>
#include <string.h>
#include "student.h"

// ===================== 4.1 Struct =====================

// Create a Student. Names longer than MAX_NAME - 1 characters are truncated
// (hint: strncpy then set '\0' at the end yourself, or use snprintf).
Student make_student(int id, const char *name, float gpa) {
    Student s;
    snprintf(s.name, sizeof(s.name), "%s", name);
    s.id = id;
    s.gpa = gpa;
    return s;
}

// Print one line in the form:  "  1001  Nguyen Van An                  3.45"
void print_student(const Student *s) {
    printf("%6d  %-30s %.2f\n", s->id, s->name, s->gpa);
}

// ===================== 4.2 Linked list =====================

// Insert at the front of the list, return the new head
Node *list_push_front(Node *head, Student s) {
    // TODO: malloc a Node, set data and next, return the new node
    Node *new = malloc(sizeof(*new));
    if (new == NULL){
        printf("Out of memory!!!");
        return NULL;
    }
    new->data= s;
    new->next= head;
    return new;
}

// Insert at the end of the list, return head (changes if the list was empty)
Node *list_push_back(Node *head, Student s) {
    // TODO
    if (head == NULL){
        return list_push_front(head, s);
    }
    Node *cur = head;
    while (cur->next != NULL){
        cur = cur->next;
    }

    Node *new = malloc(sizeof(*new));
    if (new == NULL){
        printf("Out of memory!!");
        return NULL;
    }
    new->data = s;
    cur->next = new;
    new->next = NULL;
    DEBUG_PRINT("push_back id=%d", s.id);
    return head;
}

// Number of elements
int list_length(const Node *head) {
    // TODO
    int count = 0;
    for (const Node *cur = head; cur != NULL; cur = cur->next){
        count++;
    }
    return count;
}

// Find by id; return a pointer to the Student in the list (so it can be modified), or NULL
Student *list_find(Node *head, int id) {
    if (head == NULL){
        return NULL;
    }
    while (head){
        Student *s = &(head->data);
        if(s->id == id){
            return s;
        }
        head = head->next;
    }
    return NULL;
}

// Remove the first node with the matching id (remember to free it), return the new head.
// If the id is not found, leave the list unchanged.
Node *list_remove(Node *head, int id) {
    if (head == NULL) return NULL;
    // TODO: handle removing the head node as a special case
    if (head->data.id == id){
        Node *next = head->next;
        free(head);
        return next;
    }

    Node *prev = head;
    Node *cur = head ->next;
    while (cur != NULL){
        if (cur->data.id == id){
            prev->next = cur->next;
            free(cur);
            return head;
        }
        prev = cur;
        cur = cur->next;
    }

    return head;
}

// Print the whole list
void list_print(const Node *head) {
    for (const Node *p = head; p != NULL; p = p->next)
        print_student(&p->data);
}

// Free the whole list
void list_free(Node *head) {
    while(head){
        Node *cur = head;
        head = head->next;
        free(cur);
    }
}

// ===================== 4.3 Function pointers =====================

// Comparison functions for qsort: a, b are pointers to Student.
// Return < 0 if a comes before b, 0 if equal, > 0 if a comes after b.

int compare_by_id(const void *a, const void *b) {
    const Student *x = a, *y = b;
    return x->id - y->id; // example
}

int compare_by_name(const void *a, const void *b) {
    const Student *x = a, *y = b;
    return strcmp(x->name, y->name);
}

// GPA in descending order (higher GPA first). Careful: gpa is a float, do not return x->gpa - y->gpa!
int compare_by_gpa_desc(const void *a, const void *b) {
    const Student *x = a, *y = b;

    if (x->gpa > y->gpa) return -1;
    if (x->gpa < y->gpa) return 1;
    return 0;
}

// Copy at most max elements of the list into the array out, return the number copied
int list_to_array(const Node *head, Student out[], int max) {
    int copied = 0;
    for (int i = 0; head != NULL && i < max; i++, head = head->next){
        out[i] = head->data;
        copied++;
    }
    return copied;
}

// Sort the array using the comparison function cmp
void sort_students(Student arr[], int n, StudentCompare cmp) {
    qsort(arr, n, sizeof(arr[0]), cmp);
}

// Excellent student: gpa >= 3.6
int is_excellent(const Student *s) {
    return (s->gpa >= 3.6) ? 1 : 0;
}

// Count the students that satisfy pred
int count_if(const Node *head, StudentPredicate pred) {
    // TODO: call pred(&p->data) for each node
    int count = 0;
    for(; head != NULL; head = head->next){
        pred(&head->data) ? count++ : count;
    }
    
    return count;
}
