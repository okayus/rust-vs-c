use std::env;
use std::fs;
use std::io::{BufRead, BufReader, Write};
use std::path::Path;

/// Todo構造体 - Rustでは所有権システムにより安全にメモリ管理
struct Todo {
    title: String,
    done: bool,
}

const FILE_PATH: &str = "todos.txt";

/// ファイルからTODOを読み込む
/// Result型でエラーハンドリング（TypeScriptのtry-catchに相当）
fn load_todos() -> Vec<Todo> {
    let path = Path::new(FILE_PATH);
    if !path.exists() {
        return Vec::new(); // 空のVecを返す（Vecは動的配列）
    }

    let file = match fs::File::open(path) {
        Ok(f) => f,
        Err(_) => return Vec::new(),
    };

    let reader = BufReader::new(file);
    let mut todos = Vec::new();

    for line in reader.lines() {
        if let Ok(line) = line {
            // パターンマッチで行をパース
            // "[x] タスク名" または "[ ] タスク名" 形式
            if line.len() >= 4 {
                let done = &line[1..2] == "x";
                let title = line[4..].to_string();
                todos.push(Todo { title, done });
            }
        }
    }
    todos
}

/// TODOをファイルに保存
fn save_todos(todos: &[Todo]) -> std::io::Result<()> {
    let mut file = fs::File::create(FILE_PATH)?; // ?演算子でエラー伝播
    for todo in todos {
        let mark = if todo.done { "x" } else { " " };
        writeln!(file, "[{}] {}", mark, todo.title)?;
    }
    Ok(())
}

/// TODOを追加
fn add_todo(title: &str) {
    let mut todos = load_todos();
    todos.push(Todo {
        title: title.to_string(), // &strからStringへ変換（所有権の移動）
        done: false,
    });
    if save_todos(&todos).is_ok() {
        println!("Added: {}", title);
    }
}

/// TODO一覧を表示
fn list_todos() {
    let todos = load_todos();
    if todos.is_empty() {
        println!("No todos.");
        return;
    }
    for (i, todo) in todos.iter().enumerate() {
        let mark = if todo.done { "x" } else { " " };
        println!("{}: [{}] {}", i + 1, mark, todo.title);
    }
}

/// TODOを完了にマーク
fn done_todo(index: usize) {
    let mut todos = load_todos();
    if index == 0 || index > todos.len() {
        println!("Invalid index: {}", index);
        return;
    }
    todos[index - 1].done = true; // 配列アクセス（境界チェック付き）
    if save_todos(&todos).is_ok() {
        println!("Done: {}", todos[index - 1].title);
    }
}

/// TODOを削除
fn remove_todo(index: usize) {
    let mut todos = load_todos();
    if index == 0 || index > todos.len() {
        println!("Invalid index: {}", index);
        return;
    }
    let removed = todos.remove(index - 1); // Vec::removeで要素削除
    if save_todos(&todos).is_ok() {
        println!("Removed: {}", removed.title);
    }
}

fn print_usage() {
    println!("Usage: todo <command> [args]");
    println!("Commands:");
    println!("  add <title>   - Add a new todo");
    println!("  list          - List all todos");
    println!("  done <num>    - Mark todo as done");
    println!("  remove <num>  - Remove a todo");
}

fn main() {
    // std::env::args() でコマンドライン引数を取得
    // TypeScriptのprocess.argvに相当
    let args: Vec<String> = env::args().collect();

    if args.len() < 2 {
        print_usage();
        return;
    }

    // match式でコマンドを分岐（TypeScriptのswitchより強力）
    match args[1].as_str() {
        "add" => {
            if args.len() < 3 {
                println!("Usage: todo add <title>");
            } else {
                add_todo(&args[2]);
            }
        }
        "list" => list_todos(),
        "done" => {
            if args.len() < 3 {
                println!("Usage: todo done <number>");
            } else if let Ok(n) = args[2].parse::<usize>() {
                done_todo(n);
            } else {
                println!("Invalid number: {}", args[2]);
            }
        }
        "remove" => {
            if args.len() < 3 {
                println!("Usage: todo remove <number>");
            } else if let Ok(n) = args[2].parse::<usize>() {
                remove_todo(n);
            } else {
                println!("Invalid number: {}", args[2]);
            }
        }
        _ => print_usage(),
    }
}
