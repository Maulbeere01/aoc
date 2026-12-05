import qualified Data.Set as Set

data Button 
  = Append Integer
  | Multiply Integer
  | Divide Integer
  | Replace Char Char
  | Oct
  | Bksp
  deriving Show

octal :: Integer -> Integer
octal n 
  | n < 8 = n
  | otherwise = n `mod` 8 + (octal (n `div` 8) * 10)

press :: Button -> Integer -> Integer
press (Append a) n = read $ show n ++ show a
press (Multiply a) n = a * n
press (Divide a) n = n `div` a
press (Replace a b) n =  read $ map (\c -> if c == a then b else c) $ show n
press Oct n = octal n
press Bksp n = n `div` 10

getButton :: String -> Button
getButton ('*':t) = Multiply (read t)
getButton ('/':t) = Divide (read t)
getButton [p,'-','>',s] = Replace p s
getButton "oct" = Oct
getButton "bksp" = Bksp
getButton d = Append (read d)

solve :: [Button] -> Integer -> Integer -> Set.Set Integer
solve _ 0 val = Set.singleton val
solve buttons pressLeft val = Set.insert val $ Set.unions $ map (\button -> solve buttons (pressLeft - 1) (press button val)) buttons

solve2 :: [Button] -> Set.Set Integer -> Integer -> Set.Set Integer
solve2 buttons visited val 
  | Set.member val visited = visited
  | val > 9999 = visited
  | otherwise = foldl (\acc button -> solve2 buttons acc (press button val)) (Set.insert val visited) buttons

main :: IO ()
main = do
  input <- readFile "input.txt"
  let buttons = map (getButton . drop 1 . init) $ words input
  print (sum (solve buttons 3 0))
  print (sum (solve2 buttons Set.empty 0))