# Rust 基本構文フラッシュカード

コードを読む前に押さえておきたい基本構文です。

---

## 1. 変数・定数

### Q: 変数を宣言するには？

<details>
<summary>答えを見る</summary>

```rust
let x = 10;        // 不変（変更不可）
let mut y = 20;    // 可変（変更可能）
```

Rustの変数はデフォルトで**不変**。変更したい場合は`mut`をつける。

</details>

---

### Q: 定数を宣言するには？

<details>
<summary>答えを見る</summary>

```rust
const MAX_SIZE: u32 = 100;
```

- `const`を使う
- 型注釈が必須
- 命名規則: SCREAMING_SNAKE_CASE

</details>

---

### Q: 型を明示的に指定するには？

<details>
<summary>答えを見る</summary>

```rust
let x: i32 = 10;
let name: String = String::from("Alice");
let flag: bool = true;
```

変数名の後に`: 型`を書く。

</details>

---

## 2. データ型

### Q: 主な整数型は？

<details>
<summary>答えを見る</summary>

| 型 | サイズ | 範囲 |
|---|---|---|
| i8 | 8bit | -128 〜 127 |
| i32 | 32bit | 約±21億 |
| i64 | 64bit | とても大きい |
| u8 | 8bit | 0 〜 255 |
| u32 | 32bit | 0 〜 約42億 |
| usize | ポインタサイズ | 配列のインデックスに使用 |

`i` = 符号付き、`u` = 符号なし

</details>

---

### Q: 浮動小数点型は？

<details>
<summary>答えを見る</summary>

```rust
let x: f32 = 3.14;   // 32bit
let y: f64 = 2.718;  // 64bit（デフォルト）
```

</details>

---

### Q: 文字と文字列の違いは？

<details>
<summary>答えを見る</summary>

```rust
let c: char = 'A';           // 文字（シングルクォート）
let s: &str = "hello";       // 文字列スライス（借用）
let s: String = String::from("hello");  // 文字列（所有）
```

- `char`: 1文字、4バイト（Unicode対応）
- `&str`: 文字列への参照（変更不可）
- `String`: 所有する文字列（変更可能）

</details>

---

## 3. 関数

### Q: 関数を定義するには？

<details>
<summary>答えを見る</summary>

```rust
fn add(a: i32, b: i32) -> i32 {
    a + b  // 最後の式が戻り値（セミコロンなし）
}
```

- `fn` キーワード
- 引数には型注釈が必須
- `-> 型` で戻り値の型を指定
- 最後の式が戻り値（`return`は省略可）

</details>

---

### Q: 値を返さない関数は？

<details>
<summary>答えを見る</summary>

```rust
fn greet(name: &str) {
    println!("Hello, {}!", name);
}
// 戻り値の型は省略可（暗黙的に () を返す）
```

`()` はユニット型（TypeScriptの`void`に相当）

</details>

---

### Q: 早期リターンするには？

<details>
<summary>答えを見る</summary>

```rust
fn divide(a: i32, b: i32) -> Option<i32> {
    if b == 0 {
        return None;  // 明示的なreturn
    }
    Some(a / b)
}
```

</details>

---

## 4. 制御構文

### Q: if文の書き方は？

<details>
<summary>答えを見る</summary>

```rust
if x > 0 {
    println!("positive");
} else if x < 0 {
    println!("negative");
} else {
    println!("zero");
}
```

- 条件に`()`は不要
- `{}`は必須

</details>

---

### Q: if式で値を返すには？

<details>
<summary>答えを見る</summary>

```rust
let result = if x > 0 { "positive" } else { "not positive" };
```

Rustのifは式なので値を返せる（三項演算子の代わり）

</details>

---

### Q: forループの書き方は？

<details>
<summary>答えを見る</summary>

```rust
// 範囲
for i in 0..5 {
    println!("{}", i);  // 0, 1, 2, 3, 4
}

// 配列
let arr = [1, 2, 3];
for item in arr.iter() {
    println!("{}", item);
}

// インデックス付き
for (i, item) in arr.iter().enumerate() {
    println!("{}: {}", i, item);
}
```

</details>

---

### Q: whileループの書き方は？

<details>
<summary>答えを見る</summary>

```rust
let mut count = 0;
while count < 5 {
    println!("{}", count);
    count += 1;
}
```

</details>

---

### Q: 無限ループは？

<details>
<summary>答えを見る</summary>

```rust
loop {
    // 処理
    if done {
        break;  // 脱出
    }
}

// 値を返すこともできる
let result = loop {
    if found {
        break 42;  // 42を返す
    }
};
```

</details>

---

## 5. 配列・コレクション

### Q: 固定長配列の宣言は？

<details>
<summary>答えを見る</summary>

```rust
let arr: [i32; 3] = [1, 2, 3];  // 長さ3のi32配列
let zeros = [0; 5];             // [0, 0, 0, 0, 0]
```

`[型; 長さ]` で型を指定

</details>

---

### Q: 可変長配列（Vec）の使い方は？

<details>
<summary>答えを見る</summary>

```rust
let mut v: Vec<i32> = Vec::new();
v.push(1);
v.push(2);

// マクロで初期化
let v = vec![1, 2, 3];

// アクセス
let first = v[0];        // パニックの可能性
let first = v.get(0);    // Option<&T>を返す（安全）
```

</details>

---

### Q: Vecの要素を削除するには？

<details>
<summary>答えを見る</summary>

```rust
let mut v = vec![1, 2, 3, 4, 5];

v.pop();           // 最後を削除、Some(5)を返す
v.remove(0);       // インデックス0を削除
v.retain(|x| *x > 2);  // 条件に合うものだけ残す
```

</details>

---

## 6. 構造体

### Q: 構造体を定義するには？

<details>
<summary>答えを見る</summary>

```rust
struct User {
    name: String,
    age: u32,
    active: bool,
}

let user = User {
    name: String::from("Alice"),
    age: 30,
    active: true,
};
```

</details>

---

### Q: 構造体にメソッドを追加するには？

<details>
<summary>答えを見る</summary>

```rust
struct Rectangle {
    width: u32,
    height: u32,
}

impl Rectangle {
    // メソッド（&selfを受け取る）
    fn area(&self) -> u32 {
        self.width * self.height
    }

    // 関連関数（selfなし、コンストラクタ的に使う）
    fn new(w: u32, h: u32) -> Rectangle {
        Rectangle { width: w, height: h }
    }
}

let rect = Rectangle::new(10, 20);
let a = rect.area();
```

</details>

---

## 7. 文字列

### Q: &strとStringの違いは？

<details>
<summary>答えを見る</summary>

| 型 | 所有権 | 変更 | 用途 |
|---|---|---|---|
| &str | なし（借用） | 不可 | 文字列リテラル、参照 |
| String | あり | 可 | 動的な文字列 |

```rust
let s1: &str = "hello";              // スライス
let s2: String = String::from("hello");  // 所有
let s3: String = s1.to_string();     // 変換
let s4: &str = &s2;                  // 変換
```

</details>

---

### Q: 文字列を結合するには？

<details>
<summary>答えを見る</summary>

```rust
// format!マクロ（推奨）
let s = format!("{} {}", "hello", "world");

// +演算子（左辺の所有権が移動）
let s1 = String::from("hello");
let s2 = String::from(" world");
let s3 = s1 + &s2;  // s1はもう使えない

// push_str
let mut s = String::from("hello");
s.push_str(" world");
```

</details>

---

## 8. 参照・借用

### Q: 参照を作るには？

<details>
<summary>答えを見る</summary>

```rust
let s = String::from("hello");
let r = &s;      // 不変参照
println!("{}", r);
println!("{}", s);  // sもまだ使える
```

`&`で参照を作成

</details>

---

### Q: 可変参照を作るには？

<details>
<summary>答えを見る</summary>

```rust
let mut s = String::from("hello");
let r = &mut s;   // 可変参照
r.push_str(" world");
```

- 元の変数が`mut`であること
- `&mut`で可変参照を作成
- 可変参照は同時に1つだけ

</details>

---

### Q: 借用のルールは？

<details>
<summary>答えを見る</summary>

1. **不変参照**は同時に複数OK
2. **可変参照**は同時に1つだけ
3. 不変参照と可変参照は同時に存在できない

```rust
let mut s = String::from("hello");

let r1 = &s;      // OK
let r2 = &s;      // OK
// let r3 = &mut s;  // NG: 不変参照がある間は可変参照不可
```

</details>

---

## 9. ファイル操作

### Q: ファイルを読み込むには？

<details>
<summary>答えを見る</summary>

```rust
use std::fs;

// 全体を文字列として読み込み
let content = fs::read_to_string("file.txt")?;

// 1行ずつ読み込み
use std::io::{BufRead, BufReader};
let file = fs::File::open("file.txt")?;
let reader = BufReader::new(file);
for line in reader.lines() {
    println!("{}", line?);
}
```

</details>

---

### Q: ファイルに書き込むには？

<details>
<summary>答えを見る</summary>

```rust
use std::fs::File;
use std::io::Write;

let mut file = File::create("output.txt")?;
writeln!(file, "Hello, {}!", "world")?;
```

</details>

---

## 10. エラー処理

### Q: Result型とは？

<details>
<summary>答えを見る</summary>

```rust
enum Result<T, E> {
    Ok(T),   // 成功
    Err(E),  // 失敗
}

fn divide(a: i32, b: i32) -> Result<i32, String> {
    if b == 0 {
        Err(String::from("division by zero"))
    } else {
        Ok(a / b)
    }
}
```

</details>

---

### Q: Resultを処理するには？

<details>
<summary>答えを見る</summary>

```rust
// match
match result {
    Ok(value) => println!("成功: {}", value),
    Err(e) => println!("エラー: {}", e),
}

// if let
if let Ok(value) = result {
    println!("成功: {}", value);
}

// unwrap（エラー時パニック、非推奨）
let value = result.unwrap();

// expect（エラー時メッセージ付きパニック）
let value = result.expect("エラーが発生");

// ?演算子（エラーを伝播）
let value = result?;
```

</details>

---

### Q: Option型とは？

<details>
<summary>答えを見る</summary>

```rust
enum Option<T> {
    Some(T),  // 値あり
    None,     // 値なし
}

fn find_user(id: u32) -> Option<String> {
    if id == 1 {
        Some(String::from("Alice"))
    } else {
        None
    }
}

// 使用
if let Some(name) = find_user(1) {
    println!("Found: {}", name);
}
```

nullの代わりにOption型を使う

</details>

---

### Q: ?演算子とは？

<details>
<summary>答えを見る</summary>

```rust
fn read_file() -> Result<String, std::io::Error> {
    let content = std::fs::read_to_string("file.txt")?;
    Ok(content)
}
```

- `?`はエラー時に早期リターン
- `Ok`なら中身を取り出す
- `Err`ならそのまま返す
- 戻り値が`Result`の関数内でのみ使用可

</details>
