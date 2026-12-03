{- stack script --resolver lts-14.20 -}
module Main where

import qualified Data.Text as T
import Data.List (sortOn)

waypoints :: String
waypoints = 'o' : 'y' : 'g' : 'b' : 'v' : 'r' : waypoints

exec ws prg = exec' 0 ws prg
  where
    exec' cnt  _     []                  = cnt
    exec' cnt (w:ws) (x:prg) | x == w    = exec' (cnt + 1) ws    prg 
                             | otherwise = exec' (cnt + 1) ws (x:prg)

task1 :: String -> Int
task1 = exec waypoints

task2 :: String -> Int
task2 prg = exec waypoints prg'
  where
    getVal []    = -1
    getVal (p:_) = snd p

    ord  = flip zip [0..] $ reverse $ take 6 waypoints
    f c  = getVal $ filter (\(x, _) -> x == c) ord
    prg' = flip sortOn prg f

main :: IO ()
main = do
  input <- fmap (T.unpack . T.strip . T.pack) getContents
  putStr "Task 1: "
  print $ task1 input
  putStr "Task 2: "
  print $ task2 input

