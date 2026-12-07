#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        int x = 0;
        int y = 0;
        unsigned int k = 0;
        int32_t res = 0;

        if (strcmp(cmd, "INSERT") == 0) {
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            avlset_insert(set, x);
        }
        else if (strcmp(cmd, "DELETE") == 0) {
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            avlset_delete(set, x);
        }
        else if (strcmp(cmd, "EXISTS") == 0) {
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            if (avlset_exists(set, x)) {
                printf("true\n");
            } else {
                printf("false\n");
            }
        }
        else if (strcmp(cmd, "NEXT") == 0) {
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            if (avlset_next(set, x, &res)) {
                printf("%d\n", res);
            } else {
                printf("none\n");
            }
        }
        else if (strcmp(cmd, "PREV") == 0) {
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            if (avlset_prev(set, x, &res)) {
                printf("%d\n", res);
            } else {
                printf("none\n");
            }
        }
        else if (strcmp(cmd, "KTH") == 0) {
            if (scanf("%u", &k) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            if (avlset_kth(set, k, &res)) {
                printf("%d\n", res);
            } else {
                printf("none\n");
            }
        }
        else if (strcmp(cmd, "RANK") == 0) {
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            printf("%u\n", avlset_rank(set, x));
        }
        else if (strcmp(cmd, "RANGE_COUNT") == 0) {
            if (scanf("%d %d", &x, &y) != 2) {
                status = EXIT_FAILURE;
                break;
            }
            printf("%u\n", avlset_range_count(set, x, y));
        }
        else {
            fprintf(stderr, "unknown command: %s\n", cmd);
            status = EXIT_FAILURE;
            break;
        }
    }
    avlset_destroy(set);
    return status;
}
