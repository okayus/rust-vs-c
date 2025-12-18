# C言語版 TODO CLI コード解説

TypeScript経験者向けのC言語入門ガイドです。

## 目次
1. [概要](#概要)
2. [ビルド・実行方法](#ビルド実行方法)
3. [C言語の基本概念](#c言語の基本概念)
4. [コード解説](#コード解説)
5. [TypeScriptとの比較](#typescriptとの比較)
6. [学習ポイント](#学習ポイント)

---

## 概要

シンプルなTODOリスト管理CLIツールです。
- タスクの追加・一覧・完了・削除ができます
- データはテキストファイル（`todos.txt`）に保存されます

## ビルド・実行方法

```bash
# ビルド
make

# 実行
./todo add "牛乳を買う"
./todo list
./todo done 1
./todo remove 1

# クリーンアップ
make clean
```

---

## C言語の基本概念

### ポインタ

C言語の最も重要かつ難解な概念です。メモリ上のアドレスを直接扱います。

```c
int x = 42;
int *p = &x;   // pはxのアドレスを格納（ポインタ）

printf("%d\n", x);    // 42（値）
printf("%p\n", &x);   // 0x7ffd... （アドレス）
printf("%p\n", p);    // 0x7ffd... （同じアドレス）
printf("%d\n", *p);   // 42（ポインタ経由で値を取得 = 間接参照）
```

**TypeScript比較:**
TypeScriptでは参照は暗黙的に処理されますが、Cでは明示的にアドレスを操作します。

### メモリ管理

TypeScriptではガベージコレクションが自動でメモリを解放しますが、Cでは手動で管理します。

```c
// メモリを確保
int *arr = malloc(10 * sizeof(int));

// 使用...

// 必ず解放する（忘れるとメモリリーク）
free(arr);
arr = NULL;  // 解放後はNULLにするのがベストプラクティス
```

### ヘッダファイル

```c
#include <stdio.h>   // 標準入出力（printf, fopen等）
#include <stdlib.h>  // メモリ管理（malloc, free等）
#include <string.h>  // 文字列操作（strcpy, strlen等）
```

**TypeScript比較:**
```typescript
import { something } from 'module';
```

`#include` は単純なテキスト挿入。TypeScriptの`import`とは仕組みが異なります。

---

## コード解説

### 1. プリプロセッサ指令

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_PATH "todos.txt"
#define MAX_TITLE_LEN 256
#define MAX_LINE_LEN 300
```

**詳細解説:**

#### #include
ヘッダファイルの内容をその場所に挿入します。
- `< >` : システムのヘッダ（標準ライブラリなど）
- `" "` : ユーザー定義のヘッダ

#### #define
マクロ定義。コンパイル前にテキスト置換されます。

```c
#define MAX_TITLE_LEN 256
// これ以降、MAX_TITLE_LEN は 256 に置換される
char title[MAX_TITLE_LEN];  // → char title[256];
```

**TypeScript比較:**
```typescript
const MAX_TITLE_LEN = 256;
```
違い: `#define` はコンパイル前の単純な置換。型情報なし。

---

### 2. 構造体定義

```c
typedef struct {
    char title[MAX_TITLE_LEN];
    int done;  /* 0: 未完了, 1: 完了 */
} Todo;
```

**TypeScript比較:**
```typescript
interface Todo {
    title: string;
    done: boolean;
}
```

**ポイント:**
- `char title[256]` は固定長の文字配列（TypeScriptの`string`は可変長）
- `int done` でブール値を表現（C89には`bool`型がない）
- `typedef` で `struct Todo` を単に `Todo` と書けるようにする

---

### 3. 動的配列の管理構造体

```c
typedef struct {
    Todo *items;      /* 動的配列へのポインタ */
    size_t count;     /* 現在の要素数 */
    size_t capacity;  /* 確保済みの容量 */
} TodoList;
```

**TypeScript比較:**
```typescript
// TypeScriptでは配列が自動で伸縮する
const todos: Todo[] = [];
todos.push(todo);  // 自動でサイズ拡張
```

Cでは配列のサイズ管理を自分で行う必要があります。

**図解:**
```
TodoList
┌─────────────────────────────────────┐
│ items: ──────────→ [Todo][Todo][Todo][   ][   ]
│ count: 3                              ↑ここまで使用中
│ capacity: 5       確保済み─────────────────────↑
└─────────────────────────────────────┘
```

---

### 4. 動的配列への要素追加

```c
int todolist_add(TodoList *list, const char *title, int done) {
    /* 容量が足りない場合は拡張 */
    if (list->count >= list->capacity) {
        size_t new_cap = list->capacity == 0 ? 4 : list->capacity * 2;
        Todo *new_items = realloc(list->items, new_cap * sizeof(Todo));
        if (!new_items) {
            return -1;  /* メモリ確保失敗 */
        }
        list->items = new_items;
        list->capacity = new_cap;
    }

    strncpy(list->items[list->count].title, title, MAX_TITLE_LEN - 1);
    list->items[list->count].title[MAX_TITLE_LEN - 1] = '\0';
    list->items[list->count].done = done;
    list->count++;
    return 0;
}
```

**詳細解説:**

#### ポインタと構造体
```c
int todolist_add(TodoList *list, ...)
```
- `TodoList *list` : TodoListへのポインタを受け取る
- 値渡しではなく参照渡しのように動作

#### アロー演算子 `->`
```c
list->count  // (*list).count と同じ
```
ポインタ経由で構造体メンバにアクセス

#### realloc
```c
Todo *new_items = realloc(list->items, new_cap * sizeof(Todo));
```
- 既存のメモリ領域を拡張（または新しい領域に移動）
- 失敗時は`NULL`を返す
- `sizeof(Todo)` : Todo構造体のバイト数

#### strncpy（安全な文字列コピー）
```c
strncpy(dest, src, n);
```
- 最大n文字までコピー（バッファオーバーフロー防止）
- 終端の`\0`を手動で追加する必要がある

**TypeScript比較:**
```typescript
// TypeScriptでは単純
todos.push({ title, done });
```

---

### 5. メモリ解放

```c
void todolist_free(TodoList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}
```

**重要:** `malloc`/`realloc`で確保したメモリは必ず`free`で解放する。

**TypeScript比較:**
```typescript
// 何もしなくてOK。ガベージコレクションが処理
todos = [];
```

---

### 6. ファイル読み込み

```c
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

        /* パース処理 */
        if (len >= 4 && line[0] == '[' && line[2] == ']') {
            int done = (line[1] == 'x') ? 1 : 0;
            const char *title = &line[4];
            todolist_add(list, title, done);
        }
    }

    fclose(fp);
    return 0;
}
```

**詳細解説:**

#### ファイル操作
```c
FILE *fp = fopen(FILE_PATH, "r");  // "r" = 読み込みモード
// ...
fclose(fp);  // 必ず閉じる
```

| モード | 意味 |
|--------|------|
| "r" | 読み込み |
| "w" | 書き込み（上書き） |
| "a" | 追記 |

#### fgets（1行読み込み）
```c
while (fgets(line, sizeof(line), fp)) {
```
- 1行（または指定バイト数）を読み込む
- EOFまたはエラーで`NULL`を返す

#### ポインタ演算
```c
const char *title = &line[4];
```
- `&line[4]` : 配列の4番目の要素のアドレス
- 文字列の途中からの参照を作成

**TypeScript比較:**
```typescript
const lines = fs.readFileSync(path, 'utf-8').split('\n');
for (const line of lines) {
    const title = line.slice(4);
}
```

---

### 7. ファイル書き込み

```c
int save_todos(const TodoList *list) {
    FILE *fp = fopen(FILE_PATH, "w");
    if (!fp) {
        fprintf(stderr, "Error: Cannot open file\n");
        return -1;
    }

    for (size_t i = 0; i < list->count; i++) {
        char mark = list->items[i].done ? 'x' : ' ';
        fprintf(fp, "[%c] %s\n", mark, list->items[i].title);
    }

    fclose(fp);
    return 0;
}
```

**詳細解説:**

#### fprintf（フォーマット付き書き込み）
```c
fprintf(fp, "[%c] %s\n", mark, list->items[i].title);
```

| フォーマット指定子 | 意味 |
|-------------------|------|
| %c | 文字 |
| %s | 文字列 |
| %d | 整数 |
| %zu | size_t型 |
| %f | 浮動小数点 |

#### stderr
```c
fprintf(stderr, "Error: ...\n");
```
- 標準エラー出力（`stdout`とは別）
- エラーメッセージ用

---

### 8. main関数

```c
int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage();
        return 0;
    }

    if (strcmp(argv[1], "add") == 0) {
        if (argc < 3) {
            printf("Usage: todo add <title>\n");
        } else {
            add_todo(argv[2]);
        }
    } else if (strcmp(argv[1], "list") == 0) {
        list_todos();
    }
    // ...

    return 0;
}
```

**詳細解説:**

#### コマンドライン引数
```c
int main(int argc, char *argv[])
```
- `argc` : 引数の数（argument count）
- `argv` : 引数の配列（argument vector）
- `argv[0]` : プログラム名
- `argv[1]` 以降 : ユーザーが渡した引数

**TypeScript比較:**
```typescript
const args = process.argv;
// args[0] = node, args[1] = スクリプト名, args[2]以降 = 引数
```

#### strcmp（文字列比較）
```c
if (strcmp(argv[1], "add") == 0) {
```
- 等しければ`0`を返す
- **注意:** `==`で文字列比較はできない！

```c
// NG: これはアドレスの比較になる
if (argv[1] == "add")  // 常にfalse

// OK: strcmpを使う
if (strcmp(argv[1], "add") == 0)
```

#### atoi（文字列→整数変換）
```c
int n = atoi(argv[2]);
```
- 文字列を整数に変換
- 変換できない場合は`0`を返す（エラー検出が難しい）
- より安全な代替: `strtol`

---

## TypeScriptとの比較

| 概念 | TypeScript | C |
|------|------------|---|
| 変数宣言 | `let x = 1` | `int x = 1;` |
| 定数 | `const X = 1` | `#define X 1` または `const int X = 1;` |
| 配列 | `T[]` / `Array<T>` | `T arr[N]`（固定）/ `T *arr`（動的） |
| 文字列 | `string` | `char[]` / `char *` |
| null | `null` / `undefined` | `NULL`（ポインタのみ） |
| 真偽値 | `boolean` | `int`（0=false, 非0=true） |
| 関数 | `function f(): T` | `T f()` |
| オブジェクト | `{ key: value }` | `struct` |
| エラー処理 | `try-catch` | 戻り値チェック |
| メモリ | 自動（GC） | 手動（malloc/free） |

---

## 学習ポイント

### 1. メモリリークに注意

```c
// NG: メモリリーク
void bad_function() {
    int *p = malloc(sizeof(int));
    // freeを忘れている！
}

// OK
void good_function() {
    int *p = malloc(sizeof(int));
    // 使用...
    free(p);
}
```

### 2. バッファオーバーフローに注意

```c
// NG: 危険
char buf[10];
strcpy(buf, "これは長すぎる文字列です");  // オーバーフロー！

// OK: 安全
char buf[10];
strncpy(buf, "これは長すぎる文字列です", 9);
buf[9] = '\0';
```

### 3. NULLチェックを忘れずに

```c
// NG
FILE *fp = fopen("file.txt", "r");
fgets(line, 100, fp);  // fpがNULLだとクラッシュ

// OK
FILE *fp = fopen("file.txt", "r");
if (fp == NULL) {
    fprintf(stderr, "ファイルを開けません\n");
    return -1;
}
fgets(line, 100, fp);
```

### 4. ポインタと配列の違い

```c
int arr[5] = {1, 2, 3, 4, 5};
int *p = arr;  // 配列名はポインタとして扱える

// 以下は同じ意味
arr[2]   // 3
*(arr + 2)  // 3
p[2]     // 3
*(p + 2)   // 3
```

### 5. 構造体のコピー

```c
Todo t1 = { "タスク", 0 };
Todo t2 = t1;  // 構造体は値コピー（浅いコピー）

// ポインタを含む場合は注意
typedef struct {
    char *name;  // ポインタ
} Person;

Person p1 = { malloc(100) };
Person p2 = p1;  // nameポインタがコピーされる（同じメモリを指す）
// p1.nameとp2.nameは同じアドレス → どちらかでfreeすると問題
```

---

## 次のステップ

1. [苦しんで覚えるC言語](https://9cguide.appspot.com/) - 定番入門サイト
2. [C言語入門 - とほほのWWW入門](https://www.tohoho-web.com/ex/c-lang.html)
3. Rust版のコードと比較して、安全性の違いを理解する
4. Valgrindでメモリリークを検出してみる: `valgrind ./todo list`
