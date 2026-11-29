#include "singly_linked_list.h"
#include <assert.h>
#include <stddef.h>

static void assert_order(Node *head, Node **expected, size_t length) {
  for (size_t i = 0; i < length; ++i) {
    assert(head == expected[i]);
    head = head->next;
  }
  assert(head == NULL);
}

int main(void) {
  Node a = {.data = "A", .next = NULL};
  Node b = {.data = "B", .next = NULL};
  Node c = {.data = "C", .next = NULL};
  Node d = {.data = "D", .next = NULL};
  Node *head = &a;
  a.next = &b;
  b.next = &c;
  c.next = &d;
  Node *expected[] = {&a, &b, &c, &d};

  assert(move_song(&head, 1, 3));
  expected[0] = &a;
  expected[1] = &c;
  expected[2] = &d;
  expected[3] = &b;
  assert_order(head, expected, 4);

  assert(move_song(&head, 3, 0));
  expected[0] = &b;
  expected[1] = &a;
  expected[2] = &c;
  expected[3] = &d;
  assert_order(head, expected, 4);

  assert(move_song(&head, 2, 2));
  assert_order(head, expected, 4);
  assert(!move_song(&head, 4, 0));
  assert(!move_song(&head, 0, 4));
  assert_order(head, expected, 4);

  Node *empty = NULL;
  assert(!move_song(&empty, 0, 0));
  assert(head == &b);
  return 0;
}
