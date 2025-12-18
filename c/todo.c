/*
 * TODO CLI - C言語版
 * Rustとの比較学習用
 *
 * 主な違い:
 * - メモリ管理: malloc/realloc/freeを手動で呼ぶ必要がある
 * - 文字列: char配列、バッファサイズを常に意識
 * - エラー処理: 戻り値やNULLチェック（例外なし）
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_PATH "todos.txt"
#define MAX_TITLE_LEN 256
#define MAX_LINE_LEN 300

/* Todo構造体 - Cでは固定サイズの配列を使用 */
typedef struct {
    char title[MAX_TITLE_LEN];
    int done;  /* 0: 未完了, 1: 完了 */
} Todo;

/* 動的配列を管理する構造体（Rustでは不要、Vecが自動管理） */
typedef struct {
    Todo *items;      /* 動的配列へのポインタ */
    size_t count;     /* 現在の要素数 */
    size_t capacity;  /* 確保済みの容量 */
} TodoList;

/* TodoListを初期化 */
void todolist_init(TodoList *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

/* TodoListにアイテムを追加（必要に応じてメモリ拡張） */
int todolist_add(TodoList *list, const char *title, int done) {
    /* 容量が足りない場合は拡張（realloc） */
    if (list->count >= list->capacity) {
        size_t new_cap = list->capacity == 0 ? 4 : list->capacity * 2;
        Todo *new_items = realloc(list->items, new_cap * sizeof(Todo));
        if (!new_items) {
            return -1;  /* メモリ確保失敗 */
        }
        list->items = new_items;
        list->capacity = new_cap;
    }

    /* strncpyでバッファオーバーフローを防止 */
    strncpy(list->items[list->count].title, title, MAX_TITLE_LEN - 1);
    list->items[list->count].title[MAX_TITLE_LEN - 1] = '\0';
    list->items[list->count].done = done;
    list->count++;
    return 0;
}

/* TodoListのメモリを解放（Rustでは自動で行われる） */
void todolist_free(TodoList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

/* ファイルからTODOを読み込む */
int load_todos(TodoList *list) {
    FILE *fp = fopen(FILE_PATH, "r");
    if (!fp) {
        return 0;  /* ファイルがなければ空のリスト */
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), fp)) {
        /* 改行を削除 */
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        /* "[x] タスク名" または "[ ] タスク名" をパース */
        if (len >= 4 && line[0] == '[' && line[2] == ']') {
            int done = (line[1] == 'x') ? 1 : 0;
            const char *title = &line[4];  /* ポインタ演算 */
            todolist_add(list, title, done);
        }
    }

    fclose(fp);
    return 0;
}

/* TODOをファイルに保存 */
int save_todos(const TodoList *list) {
    FILE *fp = fopen(FILE_PATH, "w");
    if (!fp) {
        fprintf(stderr, "Error: Cannot open file for writing\n");
        return -1;
    }

    for (size_t i = 0; i < list->count; i++) {
        char mark = list->items[i].done ? 'x' : ' ';
        fprintf(fp, "[%c] %s\n", mark, list->items[i].title);
    }

    fclose(fp);
    return 0;
}

/* TODOを追加 */
void add_todo(const char *title) {
    TodoList list;
    todolist_init(&list);
    load_todos(&list);

    if (todolist_add(&list, title, 0) == 0) {
        if (save_todos(&list) == 0) {
            printf("Added: %s\n", title);
        }
    }

    todolist_free(&list);  /* 必ずメモリ解放 */
}

/* TODO一覧を表示 */
void list_todos(void) {
    TodoList list;
    todolist_init(&list);
    load_todos(&list);

    if (list.count == 0) {
        printf("No todos.\n");
    } else {
        for (size_t i = 0; i < list.count; i++) {
            char mark = list.items[i].done ? 'x' : ' ';
            printf("%zu: [%c] %s\n", i + 1, mark, list.items[i].title);
        }
    }

    todolist_free(&list);
}

/* TODOを完了にマーク */
void done_todo(size_t index) {
    TodoList list;
    todolist_init(&list);
    load_todos(&list);

    if (index == 0 || index > list.count) {
        printf("Invalid index: %zu\n", index);
    } else {
        list.items[index - 1].done = 1;
        if (save_todos(&list) == 0) {
            printf("Done: %s\n", list.items[index - 1].title);
        }
    }

    todolist_free(&list);
}

/* TODOを削除 */
void remove_todo(size_t index) {
    TodoList list;
    todolist_init(&list);
    load_todos(&list);

    if (index == 0 || index > list.count) {
        printf("Invalid index: %zu\n", index);
    } else {
        char title[MAX_TITLE_LEN];
        strncpy(title, list.items[index - 1].title, MAX_TITLE_LEN);

        /* 要素を詰める（memmoveで安全にコピー） */
        for (size_t i = index - 1; i < list.count - 1; i++) {
            list.items[i] = list.items[i + 1];
        }
        list.count--;

        if (save_todos(&list) == 0) {
            printf("Removed: %s\n", title);
        }
    }

    todolist_free(&list);
}

void print_usage(void) {
    printf("Usage: todo <command> [args]\n");
    printf("Commands:\n");
    printf("  add <title>   - Add a new todo\n");
    printf("  list          - List all todos\n");
    printf("  done <num>    - Mark todo as done\n");
    printf("  remove <num>  - Remove a todo\n");
}

int main(int argc, char *argv[]) {
    /* argc/argv でコマンドライン引数を取得 */
    /* TypeScriptのprocess.argv、Rustのstd::env::args()に相当 */

    if (argc < 2) {
        print_usage();
        return 0;
    }

    /* strcmpで文字列比較（Rustはmatch式を使用） */
    if (strcmp(argv[1], "add") == 0) {
        if (argc < 3) {
            printf("Usage: todo add <title>\n");
        } else {
            add_todo(argv[2]);
        }
    } else if (strcmp(argv[1], "list") == 0) {
        list_todos();
    } else if (strcmp(argv[1], "done") == 0) {
        if (argc < 3) {
            printf("Usage: todo done <number>\n");
        } else {
            /* atoi: 文字列を整数に変換（エラー処理が弱い） */
            /* より安全にはstrtolを使用すべき */
            int n = atoi(argv[2]);
            if (n <= 0) {
                printf("Invalid number: %s\n", argv[2]);
            } else {
                done_todo((size_t)n);
            }
        }
    } else if (strcmp(argv[1], "remove") == 0) {
        if (argc < 3) {
            printf("Usage: todo remove <number>\n");
        } else {
            int n = atoi(argv[2]);
            if (n <= 0) {
                printf("Invalid number: %s\n", argv[2]);
            } else {
                remove_todo((size_t)n);
            }
        }
    } else {
        print_usage();
    }

    return 0;
}
