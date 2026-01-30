module Main where

import System.Environment (getArgs)
import System.Directory   (doesFileExist)
import System.IO          (withFile, IOMode(..), hGetContents')
import Text.Read          (readMaybe)

-- Todo型 — Rustのstruct Todoに相当
data Todo = Todo
  { title :: String
  , done  :: Bool
  }

filePath :: FilePath
filePath = "todos.txt"

-- ファイルからTODOを読み込む
-- Rustの load_todos() -> Vec<Todo> に相当
loadTodos :: IO [Todo]
loadTodos = do
  exists <- doesFileExist filePath
  if not exists
    then return []
    else withFile filePath ReadMode $ \h -> do
      content <- hGetContents' h
      return $ parseTodos (lines content)

parseTodos :: [String] -> [Todo]
parseTodos = foldr (\line acc ->
  if length line >= 4
    then let d = line !! 1 == 'x'
             t = drop 4 line
         in Todo { title = t, done = d } : acc
    else acc
  ) []

-- TODOをファイルに保存
-- Rustの save_todos(&[Todo]) に相当
saveTodos :: [Todo] -> IO ()
saveTodos todos = writeFile filePath (unlines (map formatTodo todos))

formatTodo :: Todo -> String
formatTodo todo =
  let mark = if done todo then "x" else " "
  in "[" ++ mark ++ "] " ++ title todo

-- TODOを追加
-- Rustの add_todo(&str) に相当
addTodo :: String -> IO ()
addTodo t = do
  todos <- loadTodos
  let newTodos = todos ++ [Todo { title = t, done = False }]
  saveTodos newTodos
  putStrLn $ "Added: " ++ t

-- TODO一覧を表示
-- Rustの list_todos() に相当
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

-- TODOを完了にマーク
-- Rustの done_todo(index: usize) に相当
doneTodo :: Int -> IO ()
doneTodo index = do
  todos <- loadTodos
  if index < 1 || index > length todos
    then putStrLn $ "Invalid index: " ++ show index
    else do
      let newTodos = updateAt (index - 1) (\todo -> todo { done = True }) todos
      saveTodos newTodos
      putStrLn $ "Done: " ++ title (newTodos !! (index - 1))

updateAt :: Int -> (a -> a) -> [a] -> [a]
updateAt i f xs =
  let (before, after) = splitAt i xs
  in case after of
    (x:rest) -> before ++ f x : rest
    []       -> before

-- TODOを削除
-- Rustの remove_todo(index: usize) に相当
removeTodo :: Int -> IO ()
removeTodo index = do
  todos <- loadTodos
  if index < 1 || index > length todos
    then putStrLn $ "Invalid index: " ++ show index
    else do
      let removed = todos !! (index - 1)
          newTodos = take (index - 1) todos ++ drop index todos
      saveTodos newTodos
      putStrLn $ "Removed: " ++ title removed

printUsage :: IO ()
printUsage = do
  putStrLn "Usage: todo <command> [args]"
  putStrLn "Commands:"
  putStrLn "  add <title>   - Add a new todo"
  putStrLn "  list          - List all todos"
  putStrLn "  done <num>    - Mark todo as done"
  putStrLn "  remove <num>  - Remove a todo"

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
