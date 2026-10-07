/* C11 student records exercise: a singly linked list with validated input. */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_CAPACITY 96
#define INPUT_CAPACITY 256

typedef struct Node {
    int id;
    char name[NAME_CAPACITY];
    int score;
    struct Node *next;
} Node;

enum ReadStatus { READ_EOF, READ_OK, READ_TOO_LONG };

static enum ReadStatus read_line(char *buffer, size_t capacity)
{
    int ch;
    size_t length;

    if (fgets(buffer, (int)capacity, stdin) == NULL)
        return READ_EOF;
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    } else {
        ch = getchar();
        if (ch != '\n' && ch != EOF) {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            return READ_TOO_LONG;
        }
    }
    if (length > 0 && buffer[length - 1] == '\r')
        buffer[length - 1] = '\0';
    return READ_OK;
}

/* Return false only when input has ended; malformed input is retried. */
static int read_integer(const char *prompt, int minimum, int maximum, int *value)
{
    char buffer[INPUT_CAPACITY];
    char *end;
    long parsed;
    enum ReadStatus status;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        status = read_line(buffer, sizeof(buffer));
        if (status == READ_EOF)
            return 0;
        if (status == READ_OK) {
            errno = 0;
            parsed = strtol(buffer, &end, 10);
            if (end != buffer) {
                while (isspace((unsigned char)*end))
                    ++end;
                if (*end == '\0' && errno != ERANGE &&
                    parsed >= minimum && parsed <= maximum) {
                    *value = (int)parsed;
                    return 1;
                }
            }
        }
        printf("請輸入 %d 到 %d 之間的整數。\n", minimum, maximum);
    }
}

static int read_name(char name[NAME_CAPACITY])
{
    char buffer[INPUT_CAPACITY];
    char *start;
    size_t length;
    enum ReadStatus status;

    for (;;) {
        printf("輸入名稱: ");
        fflush(stdout);
        status = read_line(buffer, sizeof(buffer));
        if (status == READ_EOF)
            return 0;
        if (status == READ_OK) {
            start = buffer;
            while (isspace((unsigned char)*start))
                ++start;
            length = strlen(start);
            while (length > 0 && isspace((unsigned char)start[length - 1]))
                --length;
            if (length > 0 && length < NAME_CAPACITY) {
                memcpy(name, start, length);
                name[length] = '\0';
                return 1;
            }
        }
        printf("名稱不可空白，且最多為 %d 個 UTF-8 位元組。\n", NAME_CAPACITY - 1);
    }
}

static Node *find_node(Node *head, int id)
{
    while (head != NULL && head->id != id)
        head = head->next;
    return head;
}

static void add_node(Node **head, int id, const char *name, int score)
{
    Node *node;
    Node **tail;

    if (find_node(*head, id) != NULL) {
        printf("代號 %d 的資料已存在\n", id);
        return;
    }
    node = malloc(sizeof(*node));
    if (node == NULL) {
        fprintf(stderr, "記憶體不足，無法新增資料。\n");
        return;
    }
    node->id = id;
    memcpy(node->name, name, strlen(name) + 1);
    node->score = score;
    node->next = NULL;
    tail = head;
    while (*tail != NULL)
        tail = &(*tail)->next;
    *tail = node;
    printf("資料新增成功\n");
}

static void remove_node(Node **head, int id)
{
    Node **link = head;
    Node *removed;

    if (*head == NULL) {
        printf("沒有資料\n");
        return;
    }
    while (*link != NULL && (*link)->id != id)
        link = &(*link)->next;
    if (*link == NULL) {
        printf("資料不存在\n");
        return;
    }
    removed = *link;
    *link = removed->next;
    free(removed);
    printf("資料已刪除\n");
}

static void print_records(const Node *head)
{
    if (head == NULL) {
        printf("沒有資料\n");
        return;
    }
    while (head != NULL) {
        printf("代號:%d\n名稱:%s\n分數:%d\n\n", head->id, head->name, head->score);
        head = head->next;
    }
}

static void free_records(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    Node *head = NULL;
    Node *record;
    int choice, id, score;
    char name[NAME_CAPACITY];

    for (;;) {
        printf("=================================\n"
               "1: 輸入學生資料\n"
               "2: 刪除學生資料\n"
               "3: 修改學生資料\n"
               "4: 列印學生資料\n"
               "5: 結束程式\n");
        if (!read_integer("輸入選單編號: ", 1, 5, &choice))
            break;
        if (choice == 5)
            break;
        switch (choice) {
        case 1:
            if (!read_integer("輸入代號: ", 1, INT_MAX, &id))
                goto finish;
            if (find_node(head, id) != NULL) {
                printf("代號 %d 的資料已存在\n", id);
                break;
            }
            if (!read_name(name) || !read_integer("輸入分數: ", 0, 100, &score))
                goto finish;
            add_node(&head, id, name, score);
            break;
        case 2:
            if (!read_integer("要刪除的代號: ", 1, INT_MAX, &id))
                goto finish;
            remove_node(&head, id);
            break;
        case 3:
            if (!read_integer("要修改的代號: ", 1, INT_MAX, &id))
                goto finish;
            record = find_node(head, id);
            if (record == NULL) {
                printf("代號 %d 資料不存在，回到主選單\n", id);
                break;
            }
            if (!read_integer("要將分數修改為: ", 0, 100, &score))
                goto finish;
            record->score = score;
            printf("資料已修改\n");
            break;
        case 4:
            print_records(head);
            break;
        default:
            break;
        }
    }
finish:
    free_records(head);
    if (ferror(stdin)) {
        fprintf(stderr, "讀取輸入失敗。\n");
        return EXIT_FAILURE;
    }
    printf("程式結束\n");
    return EXIT_SUCCESS;
}
