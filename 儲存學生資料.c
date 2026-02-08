#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int id;
    char name[20];
    int score;
    struct Node *next;
} Node;

void use_node(Node **head, int id, char *name, int score) {
    Node *current = *head;

    while (current) {
        if (current->id == id) {
            printf("代號 %d 的資料已存在\n", id);
            return;
        }
        current = current->next;
    }

    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->id = id;
    strcpy(new_node->name, name);
    new_node->score = score;
    new_node->next = NULL;

    if (!(*head)) {
        *head = new_node;
    } else {
        current = *head;
        while (current->next)
            current = current->next;
        current->next = new_node;
    }

    printf("資料新增成功\n");
}

void remove_node(Node **head, int key) {
    Node *prev = NULL;
    Node *current = *head;

    if (!(*head)) {
        printf("沒有資料\n");
        return;
    }

    while (current && current->id != key) {
        prev = current;
        current = current->next;
    }

    if (!current) {
        printf("資料不存在\n");
        return;
    }

    if (prev)
        prev->next = current->next;
    else
        *head = current->next;

    free(current);
    printf("資料已刪除\n");
}

void change_node(Node **head, int key, int score) {
    Node *current = *head;

    while (current && current->id != key)
        current = current->next;

    if (!current) {
        printf("代號 %d 資料不存在，無法修改\n", key);
        return;
    }

    current->score = score;
    printf("資料已修改\n");
}

void print(Node **head) {
    Node *current = *head;

    if (!current) {
        printf("沒有資料\n");
        return;
    }

    while (current) {
        printf("代號:%d\n名稱:%s\n分數:%d\n\n",
               current->id, current->name, current->score);
        current = current->next;
    }
}

int main() {
    Node *head = NULL;
    int type, id, score;
    char name[20];

    while (1) {
        printf("=================================\n");
        printf("1: 輸入學生資料\n");
        printf("2: 刪除學生資料\n");
        printf("3: 修改學生資料\n");
        printf("4: 列印學生資料\n");
        printf("5: 結束程式\n");
        printf("輸入選單編號: ");
        scanf("%d", &type);

        switch (type) {
        case 1:
            printf("輸入代號: ");
            scanf("%d", &id);
            printf("輸入名稱: ");
            scanf("%s", name);
            printf("輸入分數: ");
            scanf("%d", &score);
            use_node(&head, id, name, score);
            break;

        case 2:
            printf("要刪除的代號: ");
            scanf("%d", &id);
            remove_node(&head, id);
            break;

        case 3:
            printf("要修改的代號: ");
            scanf("%d", &id);

            Node *check = head;
            while (check && check->id != id)
                check = check->next;

            if (!check) {
                printf("代號 %d 資料不存在，回到主選單\n", id);
                break;
            }

            printf("要將分數修改為: ");
            scanf("%d", &score);
            change_node(&head, id, score);
            break;

        case 4:
            print(&head);
            break;

        case 5:
            printf("程式結束\n");
            return 0;

        default:
            printf("錯誤的選單編號\n");
        }
    }
}

