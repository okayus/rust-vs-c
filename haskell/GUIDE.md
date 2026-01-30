# Haskell版 TODO CLI コード解説

TypeScript経験者向けのHaskell入門ガイドです。

## 目次
1. [概要](#概要)
2. [ビルド・実行方法](#ビルド実行方法)
3. [Haskellの基本概念](#haskellの基本概念)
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
cabal build

# 実行
cabal run todo -- add "牛乳を買う"
cabal run todo -- list
cabal run todo -- done 1
cabal run todo -- remove 1
```

---

## Haskellの基本概念

### 純粋関数と副作用（IO）

Haskellの最も重要な概念です。関数は**純粋**（同じ入力には常に同じ出力）が基本で、ファイル操作や画面出力などの**副作用**は `IO` 型で明示します。

```haskell
-- 純粋な関数（副作用なし）
add :: Int -> Int -> Int
add x y = x + y

-- 副作用のある関数（IO型がつく）
greet :: String -> IO ()
greet name = putStrLn ("Hello, " ++ name)
```

TypeScriptではどの関数でも自由にファイル操作や`console.log`ができますが、Haskellでは `IO` 型がついた関数でしか副作用を起こせません。

### 不変性（Immutability）

Haskellでは**すべての値が不変**です。変数を「書き換える」のではなく、新しい値を作ります。

```haskell
-- リストに要素を追加すると「新しいリスト」が返る
let todos = [todo1, todo2]
let newTodos = todos ++ [todo3]  -- todosは変わらない
```

TypeScriptで`const`を使うのと似ていますが、Haskellでは`let`（`mut`なし）しか存在しません。

### 型推論

Haskellは強力な型推論を持っています。型注釈を省略しても、コンパイラが型を推測します。

```haskell
-- 型注釈あり（推奨：トップレベル関数には書く）
add :: Int -> Int -> Int
add x y = x + y

-- 型注釈なし（コンパイラが推論する）
add x y = x + y
```

TypeScriptの型推論よりも強力で、ほとんどの場合に正確な型を推論できます。

---

## コード解説

### 1. モジュール宣言とimport

```haskell
module Main where

import System.Environment (getArgs)
import System.Directory   (doesFileExist)
import System.IO          (withFile, IOMode(..), hGetContents')
import Text.Read          (readMaybe)
```

**TypeScript比較:**
```typescript
// TypeScriptのimportに相当
import { argv } from 'process';
import * as fs from 'fs';
```

- `module Main where` はエントリポイントとなるモジュールの宣言
- `import Module (func)` で特定の関数だけをインポート
- `IOMode(..)` の `(..)` はすべてのコンストラクタをインポート（`ReadMode`, `WriteMode` など）

---

### 2. データ型定義

```haskell
data Todo = Todo
  { title :: String
  , done  :: Bool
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
- `data` キーワードで新しい型を定義
- `{ field :: Type }` はレコード構文（フィールド名付き）
- `title` と `done` は自動的にアクセサ関数になる：
  ```haskell
  title :: Todo -> String   -- todo.title のようなもの
  done  :: Todo -> Bool     -- todo.done のようなもの
  ```
- TypeScriptのドット記法 `todo.title` の代わりに、関数として `title todo` と書く

---

### 3. 定数定義と型シグネチャ

```haskell
filePath :: FilePath
filePath = "todos.txt"
```

**TypeScript比較:**
```typescript
const filePath: string = "todos.txt";
```

**ポイント:**
- `filePath :: FilePath` は**型シグネチャ**（関数の型を宣言）
- `FilePath` は `String` の別名（`type FilePath = String`）
- Haskellでは定数も関数も同じ `=` で定義する（すべてが式）

---

### 4. ファイル読み込み関数

```haskell
loadTodos :: IO [Todo]
loadTodos = do
  exists <- doesFileExist filePath
  if not exists
    then return []
    else withFile filePath ReadMode $ \h -> do
      content <- hGetContents' h
      return $ parseTodos (lines content)
```

**詳細解説:**

#### 型シグネチャ `IO [Todo]`
```haskell
loadTodos :: IO [Todo]
```
- `IO [Todo]` は「副作用を伴い、`[Todo]`（Todoのリスト）を返す」という意味
- `[Todo]` はリスト型（TypeScriptの `Todo[]` に相当）

#### do記法
```haskell
loadTodos = do
  exists <- doesFileExist filePath
  ...
```
- `do` は副作用のある処理を順番に書くための構文
- TypeScriptの `async/await` に非常に似ている：
  ```typescript
  // TypeScript
  async function loadTodos(): Promise<Todo[]> {
      const exists = await fileExists(filePath);
      ...
  }
  ```
- `<-` はIO結果を取り出す（`await` に相当）
- `let` はIO不要の純粋な計算に使う

#### `return` の意味
```haskell
return []
```
- Haskellの `return` はTypeScript/Rustの `return` とは**まったく違う**
- 値をIO型に包む関数：`return [] :: IO [Todo]`
- 早期リターンではない（関数を終了しない）

#### `withFile` と `$`
```haskell
withFile filePath ReadMode $ \h -> do
  content <- hGetContents' h
  return $ parseTodos (lines content)
```
- `withFile` はファイルを開いて処理し、自動的に閉じる（TypeScriptの `using` に似ている）
- `\h ->` はラムダ式（TypeScriptの `(h) =>` に相当）
- `$` は括弧の省略記号。`f $ x` は `f (x)` と同じ
- `hGetContents'` は**正格読み込み**（ファイル全体を即座に読む）

#### parseTodos関数
```haskell
parseTodos :: [String] -> [Todo]
parseTodos = foldr (\line acc ->
  if length line >= 4
    then let d = line !! 1 == 'x'
             t = drop 4 line
         in Todo { title = t, done = d } : acc
    else acc
  ) []
```
- `foldr` は右畳み込み（TypeScriptの`reduceRight`に相当）
- `!!` はインデックスアクセス（`line[1]` に相当）
- `drop 4 line` は先頭4文字を除去（`line.slice(4)` に相当）
- `:` はリストの先頭に要素を追加する演算子（`[item, ...rest]` に相当）

**TypeScript比較:**
```typescript
function parseTodos(lines: string[]): Todo[] {
    return lines
        .filter(line => line.length >= 4)
        .map(line => ({
            done: line[1] === 'x',
            title: line.slice(4),
        }));
}
```

---

### 5. ファイル保存関数

```haskell
saveTodos :: [Todo] -> IO ()
saveTodos todos = writeFile filePath (unlines (map formatTodo todos))

formatTodo :: Todo -> String
formatTodo todo =
  let mark = if done todo then "x" else " "
  in "[" ++ mark ++ "] " ++ title todo
```

**詳細解説:**

#### `IO ()`
- `()` はユニット型（TypeScriptの`void`に相当）
- 「副作用があるが、意味のある戻り値はない」

#### 関数合成
```haskell
unlines (map formatTodo todos)
```
これを分解すると：
1. `map formatTodo todos` — 各TodoにformatTodoを適用（`todos.map(formatTodo)` に相当）
2. `unlines` — 文字列リストを改行で結合（`lines.join('\n')` に相当）

#### `++` 演算子
```haskell
"[" ++ mark ++ "] " ++ title todo
```
- 文字列（リスト）の結合（TypeScriptの `+` に相当）

**TypeScript比較:**
```typescript
function saveTodos(todos: Todo[]): void {
    const content = todos
        .map(todo => `[${todo.done ? 'x' : ' '}] ${todo.title}`)
        .join('\n');
    fs.writeFileSync(filePath, content + '\n');
}
```

---

### 6. TODO操作関数

#### addTodo — タスク追加
```haskell
addTodo :: String -> IO ()
addTodo t = do
  todos <- loadTodos
  let newTodos = todos ++ [Todo { title = t, done = False }]
  saveTodos newTodos
  putStrLn $ "Added: " ++ t
```
- `let` は純粋な値束縛（`<-` と違ってIOを伴わない）
- `++` でリスト末尾に追加

#### listTodos — 一覧表示
```haskell
listTodos :: IO ()
listTodos = do
  todos <- loadTodos
  if null todos
    then putStrLn "No todos."
    else mapM_ printTodo (zip [1..] todos)
  where
    printTodo (i, todo) =
      let mark = if done todo then "x" else " "
      in putStrLn $ show (i :: Int) ++ ": [" ++ mark ++ "] " ++ title todo
```
- `null` は空リスト判定（`list.length === 0` に相当）
- `zip [1..] todos` は番号とTodoをペアにする（`todos.map((todo, i) => [i+1, todo])` に相当）
- `mapM_` は各要素にIO関数を適用して結果を捨てる（`forEach` に相当）
- `where` は関数内でローカル関数を定義（`let` のfunction版）
- `show` は値を文字列に変換（`toString()` に相当）

#### doneTodo — 完了マーク
```haskell
doneTodo :: Int -> IO ()
doneTodo index = do
  todos <- loadTodos
  if index < 1 || index > length todos
    then putStrLn $ "Invalid index: " ++ show index
    else do
      let newTodos = updateAt (index - 1) (\todo -> todo { done = True }) todos
      saveTodos newTodos
      putStrLn $ "Done: " ++ title (newTodos !! (index - 1))
```
- `todo { done = True }` はレコード更新構文（元のtodoをコピーして`done`だけ変更）
- TypeScriptのスプレッド構文に相当：`{ ...todo, done: true }`

#### updateAt — リストの要素を更新
```haskell
updateAt :: Int -> (a -> a) -> [a] -> [a]
updateAt i f xs =
  let (before, after) = splitAt i xs
  in case after of
    (x:rest) -> before ++ f x : rest
    []       -> before
```
- `(a -> a)` は「aを受け取ってaを返す関数」（更新関数）
- `splitAt i xs` でリストを位置`i`で二分割
- `(x:rest)` はリストの先頭と残りに分解するパターン
- Haskellのリストには「i番目を変更する」組み込みがないため自作

---

### 7. main関数

```haskell
main :: IO ()
main = do
  args <- getArgs
  case args of
    []              -> printUsage
    ("add" : [])    -> putStrLn "Usage: todo add <title>"
    ("add" : t : _) -> addTodo t
    ("list" : _)    -> listTodos
    ("done" : [])   -> putStrLn "Usage: todo done <number>"
    ("done" : s : _) ->
      case readMaybe s :: Maybe Int of
        Just n  -> doneTodo n
        Nothing -> putStrLn $ "Invalid number: " ++ s
    ("remove" : [])   -> putStrLn "Usage: todo remove <number>"
    ("remove" : s : _) ->
      case readMaybe s :: Maybe Int of
        Just n  -> removeTodo n
        Nothing -> putStrLn $ "Invalid number: " ++ s
    _ -> printUsage
```

**詳細解説:**

#### リストのパターンマッチ
```haskell
case args of
  []              -> ...   -- 空リスト
  ("add" : [])    -> ...   -- ["add"] のみ
  ("add" : t : _) -> ...   -- "add" + 何か + 残り
  _ -> ...                  -- それ以外
```
- `:` はリストのパターン分解（head : tail）
- `_` はワイルドカード（値を無視）
- 上から順にマッチし、最初にマッチしたものが実行される

**TypeScript比較:**
```typescript
// TypeScriptではswitchと配列チェック
const [command, ...rest] = args;
switch (command) {
    case 'add':
        if (rest.length === 0) { ... }
        else { addTodo(rest[0]); }
        break;
    ...
}
```

#### Maybe型と文字列→数値変換
```haskell
case readMaybe s :: Maybe Int of
  Just n  -> doneTodo n    -- 変換成功
  Nothing -> putStrLn ...  -- 変換失敗
```
- `Maybe a` は「値があるかもしれない」型（TypeScriptの `T | undefined` に相当）
  - `Just n` — 値がある（`n`に数値が入る）
  - `Nothing` — 値がない
- `readMaybe` は安全な文字列→数値変換（`parseInt` に相当だが例外を投げない）

---

## TypeScriptとの比較

| 概念 | TypeScript | Haskell |
|------|------------|---------|
| 変数宣言 | `const x = 1` | `let x = 1`（常に不変） |
| 型注釈 | `x: number` | `x :: Int` |
| 配列 | `Array<T>` / `T[]` | `[T]`（リンクリスト） |
| オプション値 | `T \| undefined` | `Maybe T` (`Just v` / `Nothing`) |
| エラー処理 | `try-catch` | `Maybe` / `Either` |
| null | `null` / `undefined` | なし（`Maybe`を使用） |
| 文字列 | `string` | `String`（`[Char]`の別名） |
| 関数定義 | `function f(x: T): U` | `f :: T -> U` |
| 無名関数 | `(x) => x + 1` | `\x -> x + 1` |
| 配列操作 | `arr.map(f)` | `map f arr` |
| 副作用 | どこでも可能 | `IO`型で明示 |
| 非同期 | `async/await` | `do`記法 + `<-` |

---

## 学習ポイント

### 1. `<-` と `let` を使い分ける
```haskell
do
  content <- readFile "file.txt"  -- IOから値を取り出す（<-）
  let ls = lines content          -- 純粋な計算（let）
  putStrLn (head ls)
```
- `<-` はIO（副作用あり）の結果を取り出す
- `let` は純粋な計算を変数に束縛する
- 間違い：`let content = readFile "file.txt"` → 中身ではなくIO動作自体が束縛される

### 2. `$` は括弧の省略
```haskell
-- これらは同じ
putStrLn (show (1 + 2))
putStrLn $ show (1 + 2)
putStrLn $ show $ 1 + 2
```
- `$` より右側をすべて引数として渡す
- 括弧のネストが深くなるときに使う

### 3. パターンマッチを活用する
```haskell
-- NG: if-elseのネスト
if null xs then ... else if head xs == "add" then ...

-- OK: パターンマッチ
case xs of
  []          -> ...
  ("add" : _) -> ...
  _           -> ...
```

### 4. 関数はドットではなくスペースで呼ぶ
```haskell
-- TypeScript:  todo.title      array.length    str.toUpperCase()
-- Haskell:     title todo      length array    toUpper str
```
Haskellは「関数 引数」の順。ドットは使わない。

### 5. リスト操作の基本
```haskell
[1, 2, 3] ++ [4, 5]     -- 結合:   [1,2,3,4,5]
0 : [1, 2, 3]           -- 先頭追加: [0,1,2,3]
head [1, 2, 3]           -- 先頭:   1
tail [1, 2, 3]           -- 先頭以外: [2, 3]
take 2 [1, 2, 3]         -- 先頭2個: [1, 2]
drop 2 [1, 2, 3]         -- 先頭2個除去: [3]
[1, 2, 3] !! 1           -- インデックス: 2
length [1, 2, 3]          -- 長さ: 3
map (*2) [1, 2, 3]       -- 各要素を変換: [2, 4, 6]
filter even [1, 2, 3, 4] -- 絞り込み: [2, 4]
zip [1..] ["a", "b"]     -- ペアにする: [(1,"a"), (2,"b")]
```

---

## 次のステップ

1. [Learn You a Haskell for Great Good!](http://learnyouahaskell.com/) — 楽しくHaskellを学べる定番入門書
2. [すごいHaskellたのしく学ぼう!](https://www.ohmsha.co.jp/book/9784274068850/) — 上記の日本語版
3. [Real World Haskell](http://book.realworldhaskell.org/) — 実践的なHaskellプログラミング
4. Rust版のコードと比較して、関数型と手続き型の違いを理解する
