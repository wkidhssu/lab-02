#include "avlset.h"
#include <stdlib.h>

struct node {
    int32_t key;
    int height;
    uint32_t size;
    struct node *left;
    struct node *right;
};

struct AvlSet {
    struct node *root;
};

static int height(struct node *node) {
    return node ? node->height : 0;
}

static uint32_t size(struct node *node) {
    return node ? node->size : 0;
}

static void update_node(struct node *node) {
    int hl = height(node->left);
    int hr = height(node->right);

    node->height = 1 + (hl > hr ? hl : hr);
    node->size = 1 + size(node->left) + size(node->right);
}

static int balance(struct node *node) {
    return height(node->left) - height(node->right);
}

static struct node *rotate_right(struct node *root) {
    struct node *new_root = root->left;

    root->left = new_root->right;
    new_root->right = root;

    update_node(root);
    update_node(new_root);

    return new_root;
}

static struct node *rotate_left(struct node *root) {
    struct node *new_root = root->right;

    root->right = new_root->left;
    new_root->left = root;

    update_node(root);
    update_node(new_root);

    return new_root;
}

static struct node *rebalance(struct node *root) {
    if (root == NULL) {
        return NULL;
    }

    update_node(root);

    int b = balance(root);

    if (b > 1) {
        if (balance(root->left) < 0) {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }

    if (b < -1) {
        if (balance(root->right) > 0) {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }

    return root;
}

static struct node *avl_insert(struct node *root, int32_t key, int *success) {
    if (root == NULL) {
        struct node *node = malloc(sizeof(struct node));

        if (node == NULL) {
            *success = 0;
            return NULL;
        }

        node->key = key;
        node->height = 1;
        node->size = 1;
        node->left = NULL;
        node->right = NULL;

        return node;
    }

    if (key < root->key) {
        struct node *new_left = avl_insert(root->left, key, success);

        if (!*success) {
            return root;
        }

        root->left = new_left;
    }
    else if (key > root->key) {
        struct node *new_right = avl_insert(root->right, key, success);

        if (!*success) {
            return root;
        }

        root->right = new_right;
    }
    else {
        return root;
    }

    return rebalance(root);
}


static struct node *avl_delete(struct node *root, int32_t key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = avl_delete(root->left, key);
    }
    else if (key > root->key) {
        root->right = avl_delete(root->right, key);
    }
    else {
        if (root->left == NULL || root->right == NULL) {
            struct node *child = root->left ? root->left : root->right;
            free(root);
            return child;
        }

        struct node *min = root->right;
        while (min->left != NULL) {
            min = min->left;
        }

        root->key = min->key;
        root->right = avl_delete(root->right, min->key);
    }

    return rebalance(root);
}

static void tree_clear(struct node *root) {
    if (root == NULL) {
        return;
    }

    tree_clear(root->left);
    tree_clear(root->right);

    free(root);
}

static struct node const *bst_next(struct node const *root, int32_t key) {
    struct node const *res = NULL;

    while (root != NULL) {
        if (root->key > key) {
            res = root;
            root = root->left;
        } else {
            root = root->right;
        }
    }

    return res;
}

static struct node const *bst_prev(struct node const *root, int32_t key) {
    struct node const *res = NULL;

    while (root != NULL) {
        if (root->key < key) {
            res = root;
            root = root->right;
        } else {
            root = root->left;
        }
    }

    return res;
}

static struct node const *kth(struct node const *root, uint32_t k) {
    while (root != NULL) {
        uint32_t left_size = 0;

        if (root->left != NULL) {
            left_size = root->left->size;
        }

        if (k == left_size) {
            return root;
        }

        if (k < left_size) {
            root = root->left;
        } else {
            k -= left_size + 1;
            root = root->right;
        }
    }

    return NULL;
}

static uint32_t count_less(struct node const *root, int32_t key) {
    uint32_t result = 0;

    while (root != NULL) {
        if (key <= root->key) {
            root = root->left;
        } else {
            if (root->left != NULL) {
                result += root->left->size;
            }

            result += 1;
            root = root->right;
        }
    }

    return result;
}

static uint32_t count_less_equal(struct node const *root, int32_t key) {
    uint32_t result = 0;

    while (root != NULL) {
        if (key < root->key) {
            root = root->left;
        } else {
            if (root->left != NULL) {
                result += root->left->size;
            }

            result += 1;
            root = root->right;
        }
    }

    return result;
}

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (set == NULL) {
        return;
    }

    tree_clear(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    int success = 1;
    set->root = avl_insert(set->root, key, &success);
}

void avlset_delete(AvlSet *set, int32_t key) {
    set->root = avl_delete(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    struct node const *cur = set->root;

    while (cur != NULL) {
        if (key == cur->key) {
            return true;
        }

        if (key < cur->key) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }

    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    struct node const *res = bst_next(set->root, key);

    if (res == NULL) {
        return false;
    }

    *result = res->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    struct node const *res = bst_prev(set->root, key);

    if (res == NULL) {
        return false;
    }

    *result = res->key;
    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    struct node const *res = kth(set->root, k);

    if (res == NULL) {
        return false;
    }

    *result = res->key;
    return true;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    return count_less(set->root, key);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    if (left > right) {
        return 0;
    }

    return count_less_equal(set->root, right) - count_less(set->root, left);
}
