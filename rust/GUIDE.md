# Rust版 TODO CLI コード解説

TypeScript経験者向けのRust入門ガイドです。

## 目次
1. [概要](#概要)
2. [ビルド・実行方法](#ビルド実行方法)
3. [Rustの基本概念](#rustの基本概念)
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
cargo build --release

# 実行
./target/release/todo add "牛乳を買う"
./target/release/todo list
./target/release/todo done 1
./target/release/todo remove 1
```

---

## Rustの基本概念

### 所有権（Ownership）

Rustの最も重要な概念です。各値には「所有者」が1つだけ存在します。

```rust
let s1 = String::from("hello");  // s1が所有者
let s2 = s1;                      // 所有権がs2に移動（s1は使えなくなる）
// println!("{}", s1);            // コンパイルエラー！
```

TypeScriptでは参照がコピーされるだけですが、Rustでは所有権が「移動」します。

### 借用（Borrowing）

所有権を移動せずに値を参照する方法です。

```rust
fn print_length(s: &String) {  // &で借用（参照を受け取る）
    println!("{}", s.len());
}

let s = String::from("hello");
print_length(&s);  // &sで参照を渡す
println!("{}", s); // sはまだ使える
```

### 可変借用（Mutable Borrow）

値を変更したい場合は `&mut` を使います。

```rust
fn add_exclamation(s: &mut String) {
    s.push('!');
}

let mut s = String::from("hello");
add_exclamation(&mut s);
println!("{}", s);  // "hello!"
```

---

## コード解説

### 1. use文（インポート）

```rust
use std::env;
use std::fs;
use std::io::{BufRead, BufReader, Write};
use std::path::Path;
```

**TypeScript比較:**
```typescript
// TypeScriptのimportに相当
import { env } from 'process';
import * as fs from 'fs';
```

- `std` は標準ライブラリ
- `::` はモジュールの階層を区切る（TypeScriptの`.`に相当）
- `{}` で複数のアイテムをまとめてインポート

---

### 2. 構造体定義

```rust
struct Todo {
    title: String,
    done: bool,
}
```

**TypeScript比較:**
```typescript
interface Todo {
    title: string;
    done: boolean;
}
```

**ポイント:**
- `String` は所有権を持つ文字列型（ヒープに格納）
- `bool` は真偽値（TypeScriptの`boolean`）
- Rustの構造体はデフォルトでイミュータブル

---

### 3. 定数定義

```rust
const FILE_PATH: &str = "todos.txt";
```

**TypeScript比較:**
```typescript
const FILE_PATH: string = "todos.txt";
```

**ポイント:**
- `&str` は文字列スライス（参照型、固定サイズ）
- `String` と `&str` は別の型！
  - `String`: 所有権あり、可変、ヒープ
  - `&str`: 借用、不変、スタックまたは静的領域

---

### 4. ファイル読み込み関数

```rust
fn load_todos() -> Vec<Todo> {
    let path = Path::new(FILE_PATH);
    if !path.exists() {
        return Vec::new();  // 早期リターン
    }

    let file = match fs::File::open(path) {
        Ok(f) => f,
        Err(_) => return Vec::new(),
    };

    let reader = BufReader::new(file);
    let mut todos = Vec::new();

    for line in reader.lines() {
        if let Ok(line) = line {
            if line.len() >= 4 {
                let done = &line[1..2] == "x";
                let title = line[4..].to_string();
                todos.push(Todo { title, done });
            }
        }
    }
    todos
}
```

**詳細解説:**

#### 戻り値の型
```rust
fn load_todos() -> Vec<Todo>
```
- `Vec<T>` は動的配列（TypeScriptの`Array<T>`に相当）
- Rustには`return`がなくても最後の式が戻り値になる

#### パターンマッチ（match式）
```rust
let file = match fs::File::open(path) {
    Ok(f) => f,      // 成功時: ファイルハンドルを取り出す
    Err(_) => return Vec::new(),  // 失敗時: 空配列を返す
};
```

**`f`とは？（パターン変数）**

`Ok(f)`の`f`は**パターン変数**と呼ばれ、`Result`型の中身を取り出して束縛する変数名です。

```rust
// fs::File::open(path) は Result<File, Error> を返す
// Ok(f) にマッチした場合、f には File が束縛される

Ok(f) => f,
//  ↑      ↑
//  |      この f は上の f と同じ（取り出した値を返す）
//  この f に File が入る
```

変数名は自由につけられます：
```rust
Ok(file) => file,           // fileという名前でもOK
Ok(opened_file) => opened_file,  // 長い名前でもOK
Ok(x) => x,                 // 短くxでもOK
```

TypeScriptで例えると、分割代入に近い概念です：
```typescript
// TypeScriptの分割代入
const { data } = await fetchSomething();
//       ↑ これがRustのパターン変数に相当

// Rustのパターンマッチ
let file = match fs::File::open(path) {
    Ok(f) => f,  // fにファイルハンドルが入る
    // ...
};
```

**TypeScript比較:**
```typescript
// TypeScriptではtry-catchを使う
try {
    const file = fs.openSync(path);
} catch (e) {
    return [];
}
```

#### if let 構文
```rust
if let Ok(line) = line {
    // lineがOkの場合のみ実行
}
```
これは以下の省略形:
```rust
match line {
    Ok(line) => { /* 処理 */ }
    Err(_) => {}
}
```

#### スライス記法
```rust
let done = &line[1..2] == "x";  // 1文字目を取得
let title = line[4..].to_string();  // 4文字目以降
```
- `[start..end]` で部分文字列を取得
- `.to_string()` で `&str` を `String` に変換

---

### 5. ファイル保存関数

```rust
fn save_todos(todos: &[Todo]) -> std::io::Result<()> {
    let mut file = fs::File::create(FILE_PATH)?;
    for todo in todos {
        let mark = if todo.done { "x" } else { " " };
        writeln!(file, "[{}] {}", mark, todo.title)?;
    }
    Ok(())
}
```

**詳細解説:**

#### 引数の型 `&[Todo]`
- スライス型（配列の参照）
- `&Vec<Todo>` でも動くが、`&[Todo]` の方が汎用的

#### Result型と?演算子
```rust
fn save_todos(todos: &[Todo]) -> std::io::Result<()>
```
- `Result<T, E>` は成功(`Ok(T)`)または失敗(`Err(E)`)を表す
- `std::io::Result<()>` は `Result<(), std::io::Error>` の別名
- `()` は「値なし」を意味するユニット型（TypeScriptの`void`に近い）

```rust
let mut file = fs::File::create(FILE_PATH)?;
```
- `?` はエラー時に早期リターンする演算子
- これは以下と同等:
```rust
let mut file = match fs::File::create(FILE_PATH) {
    Ok(f) => f,
    Err(e) => return Err(e),
};
```

#### マクロ
```rust
writeln!(file, "[{}] {}", mark, todo.title)?;
```
- `!` が付いているのはマクロ（関数ではない）
- `writeln!` はフォーマット付きで書き込み＋改行
- `{}` はプレースホルダー（TypeScriptのテンプレートリテラル `${}` に相当）

---

### 6. main関数

```rust
fn main() {
    let args: Vec<String> = env::args().collect();

    if args.len() < 2 {
        print_usage();
        return;
    }

    match args[1].as_str() {
        "add" => { /* ... */ }
        "list" => list_todos(),
        "done" => { /* ... */ }
        "remove" => { /* ... */ }
        _ => print_usage(),  // デフォルトケース
    }
}
```

**詳細解説:**

#### コマンドライン引数
```rust
let args: Vec<String> = env::args().collect();
```
- `env::args()` はイテレータを返す
- `.collect()` でイテレータを`Vec`に変換
- `args[0]` はプログラム名、`args[1]` 以降が引数

**TypeScript比較:**
```typescript
const args = process.argv;  // args[0]はnode, args[1]はスクリプト名
```

#### match式のパターン
```rust
match args[1].as_str() {
    "add" => { /* ... */ }
    _ => print_usage(),  // _ はワイルドカード
}
```
- `as_str()` で `String` を `&str` に変換
- `_` は「それ以外すべて」にマッチ
- matchは全パターンを網羅する必要がある

#### 文字列→数値変換
```rust
if let Ok(n) = args[2].parse::<usize>() {
    done_todo(n);
}
```
- `.parse::<型>()` で文字列を数値に変換
- `Result<usize, ParseIntError>` を返す
- `if let Ok(n)` で成功時のみ処理

---

## TypeScriptとの比較

| 概念 | TypeScript | Rust |
|------|------------|------|
| 変数宣言 | `let x = 1` | `let x = 1` (不変) / `let mut x = 1` (可変) |
| 型注釈 | `x: number` | `x: i32` |
| 配列 | `Array<T>` / `T[]` | `Vec<T>` |
| オプション値 | `T \| undefined` | `Option<T>` |
| エラー処理 | `try-catch` | `Result<T, E>` + `?` 演算子 |
| null | `null` / `undefined` | なし（`Option<T>`を使用） |
| 文字列 | `string` | `String`（所有）/ `&str`（借用）|
| 関数定義 | `function f(): T` | `fn f() -> T` |
| インポート | `import` | `use` |

---

## 学習ポイント

### 1. 所有権を意識する
```rust
// NG: 所有権が移動してしまう
fn process(s: String) { /* ... */ }
let s = String::from("hello");
process(s);
// println!("{}", s);  // エラー！

// OK: 借用を使う
fn process(s: &String) { /* ... */ }
let s = String::from("hello");
process(&s);
println!("{}", s);  // OK
```

### 2. mutを忘れずに
```rust
let mut todos = Vec::new();  // mutがないと要素を追加できない
todos.push(todo);
```

### 3. Result/Optionを適切に処理
```rust
// NG: unwrap()の乱用（パニックの原因）
let file = fs::File::open(path).unwrap();

// OK: matchやif letで処理
let file = match fs::File::open(path) {
    Ok(f) => f,
    Err(e) => {
        eprintln!("Error: {}", e);
        return;
    }
};
```

### 4. 型変換は明示的に
```rust
let s: String = "hello".to_string();  // &str → String
let s: &str = string.as_str();         // String → &str

let n: i32 = "42".parse().unwrap();   // &str → i32
let s: String = n.to_string();         // i32 → String
```

---

## 次のステップ

1. [The Rust Programming Language](https://doc.rust-jp.rs/book-ja/) - 公式チュートリアル（日本語）
2. [Rust by Example](https://doc.rust-jp.rs/rust-by-example-ja/) - 例で学ぶRust
3. C版のコードと比較して、メモリ管理の違いを理解する
