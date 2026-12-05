#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct _node {
    char item;
    struct _node *left;
    struct _node *right;
} t_node;

typedef struct {
    t_node *root;
    int n;
} t_binary_tree;

t_binary_tree* create_tree();
int build_tree(t_binary_tree*, const char*);
void clear_tree(t_binary_tree*);
void destroy_tree(t_binary_tree*);
t_node* search(t_binary_tree*, char);
int height(t_node*);
void pre_order(t_node*);
void in_order(t_node*);
void post_order(t_node*);
void print_tree(t_binary_tree*);

#endif
