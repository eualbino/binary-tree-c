#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"binary_tree.h"

#define MAX_LINE 4096

void trim_line_end(char *line) {
    line[strcspn(line, "\r\n")] = '\0';
}

void run_create(t_binary_tree *tree, const char *args) {
    if (!build_tree(tree, args)) {
        printf("invalid\n");
    }
}

void run_height(t_binary_tree *tree, const char *args) {
    char item;
    if (sscanf(args, " %c", &item) != 1) {
        printf("invalid\n");
        return;
    }
    t_node *node = search(tree, item);
    if (node == NULL) {
        printf("node not found\n");
        return;
    }
    printf("%d\n", height(node));
}

int run_command(t_binary_tree *tree, const char *command, const char *args) {
    if (strcmp(command, "create") == 0) {
        run_create(tree, args);
    } else if (strcmp(command, "pre") == 0) {
        pre_order(tree->root);
        printf("\n");
    } else if (strcmp(command, "in") == 0) {
        in_order(tree->root);
        printf("\n");
    } else if (strcmp(command, "post") == 0) {
        post_order(tree->root);
        printf("\n");
    } else if (strcmp(command, "height") == 0) {
        run_height(tree, args);
    } else if (strcmp(command, "print") == 0) {
        print_tree(tree);
    } else if (strcmp(command, "exit") == 0) {
        return 0;
    } else {
        printf("invalid command\n");
    }
    return 1;
}

int main() {
    t_binary_tree *tree = create_tree();
    char line[MAX_LINE];
    char command[MAX_LINE];
    int running = 1;

    while (running && fgets(line, MAX_LINE, stdin) != NULL) {
        trim_line_end(line);
        int length = 0;
        if (sscanf(line, " %s%n", command, &length) != 1) {
            continue;
        }
        running = run_command(tree, command, line + length);
    }

    destroy_tree(tree);
    return 0;
}
