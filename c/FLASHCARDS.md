# C言語 基本構文フラッシュカード

コードを読む前に押さえておきたい基本構文です。

---

## 1. 変数・定数

### Q: 変数を宣言するには？

<details>
<summary>答えを見る</summary>

```c
int x = 10;
double y = 3.14;
char c = 'A';
```

**型が先、変数名が後**（TypeScriptとは逆）

</details>

---

### Q: 定数を宣言するには？

<details>
<summary>答えを見る</summary>

```c
// プリプロセッサマクロ（よく使う）
#define MAX_SIZE 100

// const修飾子
const int MAX_VALUE = 100;
```

`#define`はコンパイル前のテキスト置換

</details>

---

### Q: 複数の変数を同時に宣言するには？

<details>
<summary>答えを見る</summary>

```c
int a, b, c;
int x = 1, y = 2, z = 3;
```

同じ型の変数はカンマで区切れる

</details>

---

## 2. データ型

### Q: 主な整数型は？

<details>
<summary>答えを見る</summary>

| 型 | 一般的なサイズ | 用途 |
|---|---|---|
| char | 1バイト | 文字、小さい整数 |
| short | 2バイト | 小さい整数 |
| int | 4バイト | 一般的な整数 |
| long | 4〜8バイト | 大きい整数 |
| long long | 8バイト | とても大きい整数 |

`unsigned`をつけると符号なし（0以上）

```c
unsigned int count = 0;
```

</details>

---

### Q: 浮動小数点型は？

<details>
<summary>答えを見る</summary>

```c
float f = 3.14f;     // 32bit（fサフィックス）
double d = 3.14159;  // 64bit（デフォルト）
```

</details>

---

### Q: 真偽値の扱いは？

<details>
<summary>答えを見る</summary>

```c
// C89: bool型がない
int flag = 1;  // 0=false, 非0=true

// C99以降: stdbool.hを使う
#include <stdbool.h>
bool flag = true;
```

条件式では **0がfalse、それ以外がtrue**

</details>

---

### Q: size_t型とは？

<details>
<summary>答えを見る</summary>

```c
size_t len = strlen("hello");  // 5
```

- 配列のサイズやインデックスに使う符号なし整数型
- `sizeof`演算子が返す型
- printfでは`%zu`で出力

</details>

---

## 3. 関数

### Q: 関数を定義するには？

<details>
<summary>答えを見る</summary>

```c
int add(int a, int b) {
    return a + b;
}
```

**戻り値の型 関数名(引数) { 本体 }**

</details>

---

### Q: 値を返さない関数は？

<details>
<summary>答えを見る</summary>

```c
void greet(const char *name) {
    printf("Hello, %s!\n", name);
}
```

戻り値の型に`void`を指定

</details>

---

### Q: 関数プロトタイプとは？

<details>
<summary>答えを見る</summary>

```c
// プロトタイプ宣言（ファイル先頭やヘッダに書く）
int add(int a, int b);

// 実装はあとで
int add(int a, int b) {
    return a + b;
}
```

関数を使う前に宣言が必要

</details>

---

## 4. 制御構文

### Q: if文の書き方は？

<details>
<summary>答えを見る</summary>

```c
if (x > 0) {
    printf("positive\n");
} else if (x < 0) {
    printf("negative\n");
} else {
    printf("zero\n");
}
```

条件は`()`で囲む必要がある

</details>

---

### Q: 三項演算子は？

<details>
<summary>答えを見る</summary>

```c
int max = (a > b) ? a : b;
```

`条件 ? 真の値 : 偽の値`

</details>

---

### Q: forループの書き方は？

<details>
<summary>答えを見る</summary>

```c
for (int i = 0; i < 5; i++) {
    printf("%d\n", i);
}

// 配列を回す
int arr[] = {1, 2, 3};
int len = sizeof(arr) / sizeof(arr[0]);
for (int i = 0; i < len; i++) {
    printf("%d\n", arr[i]);
}
```

`for (初期化; 条件; 更新) { 本体 }`

</details>

---

### Q: whileループの書き方は？

<details>
<summary>答えを見る</summary>

```c
int count = 0;
while (count < 5) {
    printf("%d\n", count);
    count++;
}

// do-while（最低1回実行）
do {
    printf("%d\n", count);
    count++;
} while (count < 5);
```

</details>

---

### Q: switch文の書き方は？

<details>
<summary>答えを見る</summary>

```c
switch (command) {
    case 1:
        printf("one\n");
        break;  // breakを忘れると次のcaseに落ちる
    case 2:
        printf("two\n");
        break;
    default:
        printf("other\n");
}
```

</details>

---

## 5. 配列

### Q: 配列を宣言するには？

<details>
<summary>答えを見る</summary>

```c
int arr[5];                    // 未初期化
int arr[5] = {1, 2, 3, 4, 5};  // 初期化
int arr[] = {1, 2, 3};         // サイズ自動
```

**サイズは固定**（宣言時に決まる）

</details>

---

### Q: 配列のサイズを取得するには？

<details>
<summary>答えを見る</summary>

```c
int arr[] = {1, 2, 3, 4, 5};
size_t size = sizeof(arr) / sizeof(arr[0]);  // 5
```

**注意:** 関数に渡すとポインタになるのでこの方法は使えない

</details>

---

### Q: 動的配列を作るには？

<details>
<summary>答えを見る</summary>

```c
int *arr = malloc(5 * sizeof(int));  // 5要素分確保
if (arr == NULL) {
    // メモリ確保失敗
}

arr[0] = 10;
arr[1] = 20;

// 拡張
arr = realloc(arr, 10 * sizeof(int));  // 10要素に拡張

// 必ず解放
free(arr);
```

</details>

---

## 6. 構造体

### Q: 構造体を定義するには？

<details>
<summary>答えを見る</summary>

```c
struct User {
    char name[50];
    int age;
};

// 使用
struct User user1;
user1.age = 30;

// typedefで短く
typedef struct {
    char name[50];
    int age;
} User;

User user2 = {"Alice", 25};
```

</details>

---

### Q: 構造体のメンバにアクセスするには？

<details>
<summary>答えを見る</summary>

```c
User user = {"Alice", 30};

// ドット演算子
printf("%s\n", user.name);

// ポインタ経由ではアロー演算子
User *p = &user;
printf("%s\n", p->name);  // (*p).name と同じ
```

</details>

---

### Q: 構造体を関数に渡すには？

<details>
<summary>答えを見る</summary>

```c
// 値渡し（コピーされる）
void print_user(User u) {
    printf("%s: %d\n", u.name, u.age);
}

// ポインタ渡し（効率的、変更可能）
void birthday(User *u) {
    u->age++;
}

User user = {"Alice", 30};
print_user(user);
birthday(&user);  // アドレスを渡す
```

</details>

---

## 7. 文字列

### Q: 文字列を宣言するには？

<details>
<summary>答えを見る</summary>

```c
char str1[] = "hello";           // 配列（変更可）
char *str2 = "hello";            // ポインタ（変更不可）
char str3[10] = "hello";         // サイズ指定
```

Cの文字列は`\0`（ヌル文字）で終わるchar配列

```
"hello" → ['h']['e']['l']['l']['o']['\0']
```

</details>

---

### Q: 文字列の長さを取得するには？

<details>
<summary>答えを見る</summary>

```c
#include <string.h>

char str[] = "hello";
size_t len = strlen(str);  // 5（\0を含まない）
```

</details>

---

### Q: 文字列をコピーするには？

<details>
<summary>答えを見る</summary>

```c
char src[] = "hello";
char dest[10];

// strcpy（危険：バッファオーバーフローの可能性）
strcpy(dest, src);

// strncpy（安全：最大n文字）
strncpy(dest, src, sizeof(dest) - 1);
dest[sizeof(dest) - 1] = '\0';  // 終端を保証
```

</details>

---

### Q: 文字列を比較するには？

<details>
<summary>答えを見る</summary>

```c
char s1[] = "hello";
char s2[] = "hello";

// NG: アドレスの比較になる
if (s1 == s2) { }  // false

// OK: strcmpを使う
if (strcmp(s1, s2) == 0) {  // 等しければ0
    printf("same\n");
}
```

</details>

---

### Q: 文字列を結合するには？

<details>
<summary>答えを見る</summary>

```c
char dest[20] = "hello";
strcat(dest, " world");  // "hello world"

// 安全版
strncat(dest, " world", sizeof(dest) - strlen(dest) - 1);
```

</details>

---

## 8. ポインタ

### Q: ポインタとは？

<details>
<summary>答えを見る</summary>

```c
int x = 10;
int *p = &x;   // pはxのアドレスを格納

printf("%d\n", x);    // 10（値）
printf("%p\n", &x);   // 0x7ffd...（アドレス）
printf("%p\n", p);    // 同じアドレス
printf("%d\n", *p);   // 10（間接参照）
```

- `&` : アドレス取得
- `*` : 間接参照（ポインタが指す値を取得）

</details>

---

### Q: ポインタを使って値を変更するには？

<details>
<summary>答えを見る</summary>

```c
void double_it(int *p) {
    *p = *p * 2;
}

int x = 5;
double_it(&x);  // xは10になる
```

関数で呼び出し元の変数を変更したい場合に使う

</details>

---

### Q: 配列とポインタの関係は？

<details>
<summary>答えを見る</summary>

```c
int arr[] = {10, 20, 30};
int *p = arr;  // 配列名はポインタとして扱える

// 以下はすべて同じ
arr[1]      // 20
*(arr + 1)  // 20
p[1]        // 20
*(p + 1)    // 20
```

</details>

---

### Q: NULLポインタとは？

<details>
<summary>答えを見る</summary>

```c
int *p = NULL;  // どこも指さないポインタ

// 使用前にチェック
if (p != NULL) {
    printf("%d\n", *p);
}
```

NULLチェックを忘れるとクラッシュの原因に

</details>

---

## 9. ファイル操作

### Q: ファイルを開く/閉じるには？

<details>
<summary>答えを見る</summary>

```c
FILE *fp = fopen("file.txt", "r");  // 読み込みモード
if (fp == NULL) {
    perror("Error");  // エラーメッセージ表示
    return 1;
}

// 処理...

fclose(fp);  // 必ず閉じる
```

| モード | 意味 |
|---|---|
| "r" | 読み込み |
| "w" | 書き込み（上書き） |
| "a" | 追記 |
| "rb" | バイナリ読み込み |

</details>

---

### Q: ファイルから1行ずつ読むには？

<details>
<summary>答えを見る</summary>

```c
FILE *fp = fopen("file.txt", "r");
char line[256];

while (fgets(line, sizeof(line), fp) != NULL) {
    printf("%s", line);  // 改行も含まれる
}

fclose(fp);
```

</details>

---

### Q: ファイルに書き込むには？

<details>
<summary>答えを見る</summary>

```c
FILE *fp = fopen("output.txt", "w");
if (fp == NULL) return 1;

fprintf(fp, "Hello, %s!\n", "World");
fputs("Another line\n", fp);

fclose(fp);
```

</details>

---

## 10. エラー処理

### Q: エラーを検出するには？

<details>
<summary>答えを見る</summary>

```c
// 戻り値でチェック
FILE *fp = fopen("file.txt", "r");
if (fp == NULL) {
    // エラー処理
}

// malloc/reallocの失敗チェック
int *p = malloc(sizeof(int) * 100);
if (p == NULL) {
    fprintf(stderr, "メモリ確保失敗\n");
    exit(1);
}
```

Cには例外がない。**戻り値で成功/失敗を判定**

</details>

---

### Q: perrorとは？

<details>
<summary>答えを見る</summary>

```c
FILE *fp = fopen("nofile.txt", "r");
if (fp == NULL) {
    perror("fopen");  // "fopen: No such file or directory"
}
```

最後のエラー（errno）に対応するメッセージを表示

</details>

---

### Q: errnoとは？

<details>
<summary>答えを見る</summary>

```c
#include <errno.h>

FILE *fp = fopen("nofile.txt", "r");
if (fp == NULL) {
    printf("Error code: %d\n", errno);
    // ENOENT (2) = ファイルが存在しない
}
```

システムコールのエラーコードを格納するグローバル変数

</details>

---

### Q: プログラムを終了するには？

<details>
<summary>答えを見る</summary>

```c
#include <stdlib.h>

// 正常終了
return 0;        // mainから
exit(0);         // どこからでも

// エラー終了
return 1;
exit(EXIT_FAILURE);  // 1と同じ
```

</details>

---

## おまけ: よく使うヘッダファイル

### Q: 主要なヘッダファイルは？

<details>
<summary>答えを見る</summary>

| ヘッダ | 機能 |
|---|---|
| stdio.h | 入出力（printf, scanf, fopen等） |
| stdlib.h | 一般ユーティリティ（malloc, free, exit等） |
| string.h | 文字列操作（strlen, strcpy, strcmp等） |
| stdbool.h | bool型（C99以降） |
| stdint.h | 固定サイズ整数型（int32_t等） |
| errno.h | エラーコード |
| math.h | 数学関数（sin, cos, sqrt等） |

</details>
