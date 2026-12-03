{- stack script --resolver lts-24.55 --package containers -}

module Main where

import qualified Data.Map as M
import Data.List (sortOn)

countFreq :: [Int] -> M.Map Int Int
countFreq xs = foldl inc M.empty xs
  where
    add Nothing    = Just 1
    add v@(Just n) = fmap (+1) v

    inc mp x = M.alter add x mp

swap :: (a, b) -> (b, a)
swap (x, y) = (y, x)

-- task :: ((Int, Int) -> Int) -> [Int] -> Int
task f = product . map snd . take 3 . sortOn f . map swap . M.toList . countFreq

-- task1 :: [Int] -> Int
task1 = task $ ((*) (-1) . fst)

-- task2 :: [Int] -> Int
task2 = task fst

main :: IO ()
main = do
  input <- flip fmap getContents $ map read . lines
  putStr "Task 1: "
  print $ task1 input
  putStr "Task 2: "
  print $ task2 input
