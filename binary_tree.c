#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include"binary_tree.h"

t_binary_tree* create_tree() {
    t_binary_tree *tree = malloc(sizeof(t_binary_tree));
    tree->root = NULL;
    tree->n = 0;
    return tree;
}

t_node* create_node(char item) {
    t_node *node = malloc(sizeof(t_node));
    node->item = item;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void destroy_nodes(t_node *node) {
    if (node != NULL) {
        destroy_nodes(node->left);
        destroy_nodes(node->right);
        free(node);
    }
}

void clear_tree(t_binary_tree *tree) {
    destroy_nodes(tree->root);
    tree->root = NULL;
    tree->n = 0;
}

void destroy_tree(t_binary_tree *tree) {
    clear_tree(tree);
    free(tree);
}

void skip_spaces(const char *expr, int *pos) {
    while (isspace((unsigned char) expr[*pos])) {
        (*pos)++;
    }
}

int expect(const char *expr, int *pos, char expected) {
    skip_spaces(expr, pos);
    if (expr[*pos] != expected) {
        return 0;
    }
    (*pos)++;
    return 1;
}

int has_balanced_parentheses(const char *expr) {
    int open = 0;
    int i = 0;
    while (expr[i] != '\0') {
        if (expr[i] == '(') {
            open++;
        } else if (expr[i] == ')') {
            open--;
            if (open < 0) {
                return 0;
            }
        }
        i++;
    }
    return open == 0;
}

int is_valid_item(char c) {
    return isgraph((unsigned char) c) && c != '(' && c != ')' && c != ',';
}

int parse_subtree(const char *expr, int *pos, t_node **node, int *count);

int parse_node_content(const char *expr, int *pos, t_node **node, int *count) {
    skip_spaces(expr, pos);
    if (!is_valid_item(expr[*pos])) {
        return 0;
    }
    *node = create_node(expr[*pos]);
    (*count)++;
    (*pos)++;

    if (!expect(expr, pos, ',')) {
        return 0;
    }
    if (!parse_subtree(expr, pos, &(*node)->left, count)) {
        return 0;
    }
    if (!expect(expr, pos, ',')) {
        return 0;
    }
    return parse_subtree(expr, pos, &(*node)->right, count);
}

int parse_subtree(const char *expr, int *pos, t_node **node, int *count) {
    *node = NULL;
    if (!expect(expr, pos, '(')) {
        return 0;
    }
    skip_spaces(expr, pos);
    if (expr[*pos] == ')') {
        (*pos)++;
        return 1;
    }
    if (!parse_node_content(expr, pos, node, count)) {
        return 0;
    }
    return expect(expr, pos, ')');
}

int build_tree(t_binary_tree *tree, const char *expr) {
    t_node *root = NULL;
    int pos = 0;
    int count = 0;

    if (!has_balanced_parentheses(expr)) {
        return 0;
    }

    int ok = parse_subtree(expr, &pos, &root, &count);
    skip_spaces(expr, &pos);
    if (!ok || expr[pos] != '\0') {
        destroy_nodes(root);
        return 0;
    }

    clear_tree(tree);
    tree->root = root;
    tree->n = count;
    return 1;
}

t_node* search_rec(t_node *node, char item) {
    if (node == NULL || node->item == item) {
        return node;
    }
    t_node *found = search_rec(node->left, item);
    if (found != NULL) {
        return found;
    }
    return search_rec(node->right, item);
}

t_node* search(t_binary_tree *tree, char item) {
    return search_rec(tree->root, item);
}

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int height(t_node *node) {
    if (node == NULL) {
        return 0;
    }
    return 1 + max_int(height(node->left), height(node->right));
}

void pre_order(t_node *node) {
    if (node != NULL) {
        printf("%c ", node->item);
        pre_order(node->left);
        pre_order(node->right);
    }
}

void in_order(t_node *node) {
    if (node != NULL) {
        in_order(node->left);
        printf("%c ", node->item);
        in_order(node->right);
    }
}

void post_order(t_node *node) {
    if (node != NULL) {
        post_order(node->left);
        post_order(node->right);
        printf("%c ", node->item);
    }
}

void print_tree_rec(t_node *node, int x) {
    int i = 0;
    if (node == NULL) {
        return;
    } else {
        print_tree_rec(node->right, x + 2);
        i = 0;
        while (i < x) {
            printf("  ");
            i++;
        }
        printf("%c\n", node->item);
        print_tree_rec(node->left, x + 2);
    }
}

void print_tree(t_binary_tree *tree) {
    print_tree_rec(tree->root, 0);
}
