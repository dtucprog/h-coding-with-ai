#include "singly_linked_list.h"
#include <errno.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

constexpr size_t TRACK_TITLE_SIZE = 60;

#define PLAYLIST_IN_PATH "playlist.txt"
#define PLAYLIST_OUT_PATH "playlist-out.txt"
// To avoid unnecessary complexity, we fix the filenames instead of getting them
// through runtime parameters.

typedef char Track[TRACK_TITLE_SIZE];
Node *playlist;

/// Removes trailing newline from the line, if it exists.
/// Note: Some lines may not have a newline, e.g., last line in a file,
/// therefore we have to check for presence.
char *remove_newline_if_exists(char *line) {
  if (line[strlen(line) - 1] == '\n')
    line[strlen(line) - 1] = '\0';
  return line;
}

/// Reads lines from at `filename`, creates a node for each line and inserts
/// nodes to `list`.
Node **load_file(const char *filename, Node **list) {
  auto f = fopen(filename, "r");
  if (!f) {
    perror(PLAYLIST_IN_PATH);
    exit(EXIT_FAILURE);
  }
  char line[TRACK_TITLE_SIZE];

  while (fgets(line, TRACK_TITLE_SIZE, f)) {
    remove_newline_if_exists(line);

    auto new_node = (Node *)malloc(sizeof(Node));
    new_node->next = nullptr;
    auto data = (Track *)malloc(sizeof(Track));
    new_node->data = data;

    strcpy(new_node->data, line);
    insert_at(list, list_len(*list), new_node);
  }
  fclose(f);
  return list;
}

/// Saves `list` contents to the file at `filename`.
void save_file(const char *filename, Node *list) {
  auto f = fopen(filename, "w");

  // Move through the list and save the tracks to the file
  // Note: You have to cast the data to print the track to the file as follows:
  // `*(Data *)current->data`, which is the same as `(char *)current->data`.
  // We need this cast, because `data` is a pointer to everything (`void *`).
  Node *current = list;
  while (current) {
    fprintf(f, "%s\n", *(Track *)current->data);
    current = current->next;
  }

  // or less efficient:
  /* for (size_t i = 0; i < list_len(playlist); ++i) {
    fprintf(f, "%s\n", (char *)current->data);
    current = current->next;
  } */

  fclose(f);
}

void print_tracks(const Node *const playlist) {
  auto current = playlist;
  for (size_t i = 1; current; i++, current = current->next)
    printf("%2zu: %s\n", i, (char *)current->data);
}

static bool parse_position(const char *text, size_t *position) {
  if (!text || !*text || *text == '-')
    return false;

  char *end;
  errno = 0;
  unsigned long long parsed = strtoull(text, &end, 10);
  if (errno || end == text || *end || !parsed || parsed > SIZE_MAX)
    return false;

  *position = (size_t)(parsed - 1);
  return true;
}

static void search_tracks(const Node *playlist, const char *query) {
  bool found = false;
  size_t position = 1;
  for (auto current = playlist; current; current = current->next, ++position) {
    if (strstr((const char *)current->data, query)) {
      printf("%2zu: %s\n", position, (const char *)current->data);
      found = true;
    }
  }
  if (!found)
    printf("No tracks found matching \"%s\".\n", query);
}

static void print_usage(const char *program) {
  fprintf(stderr,
          "Usage: %s [--move FROM TO | --search TEXT]\n"
          "Positions are 1-based. Search matches track titles/artists "
          "case-sensitively.\n",
          program);
}

int main(int argc, char **argv) {
  if (argc != 1 &&
      !(argc == 4 && strcmp(argv[1], "--move") == 0) &&
      !(argc == 3 && strcmp(argv[1], "--search") == 0)) {
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }

  size_t from, to;
  if (argc == 4 &&
      (!parse_position(argv[2], &from) || !parse_position(argv[3], &to))) {
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }

  load_file(PLAYLIST_IN_PATH, &playlist);

  if (argc == 3) {
    search_tracks(playlist, argv[2]);
    return EXIT_SUCCESS;
  }

  if (argc == 4) {
    if (!move_song(&playlist, from, to)) {
      fprintf(stderr, "Cannot move a track: positions must be within the playlist.\n");
      return EXIT_FAILURE;
    }
    puts("Updated playlist:");
    print_tracks(playlist);
    save_file(PLAYLIST_OUT_PATH, playlist);
    return EXIT_SUCCESS;
  }

  puts("Loaded tracks:");
  print_tracks(playlist);

  // Deletion
  size_t node_index_to_del = 4;
  free(delete_at(&playlist, node_index_to_del));

  // Insertion
  Node node = {.data = "Tarkan – Şımarık 💋", .next = nullptr};
  insert_at(&playlist, 3, &node);

  save_file(PLAYLIST_OUT_PATH, playlist);
}