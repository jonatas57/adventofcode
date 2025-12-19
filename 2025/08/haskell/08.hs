{- stack script --resolver lts-14.20 -}
module Main where

import Data.List (sort)
import qualified Data.Vector as V

type Point = (Int, Int, Int)

(.*) :: Point -> Point -> Int
(x1, y1, z1) .* (x2, y2, z2) = x1 * x2 + y1 * y2 + z1 * z2

(.-) :: Point -> Point -> Point
(x1, y1, z1) .- (x2, y2, z2) = (x1 - x2, y1 - y2, z1 - z2)

dist2 :: Point -> Point -> Int
dist2 x y = del .* del
  where
    del = x .- y

parse :: String -> Point
parse s = (x, y, z)
  where
    x   = read $ takeWhile (/= ',') s
    s'  = tail $ dropWhile (/= ',') s
    y   = read $ takeWhile (/= ',') s'
    s'' = tail $ dropWhile (/= ',') s'
    z   = read $ takeWhile (/= ',') s''

dists :: [Point] -> [(Int, Int, Int)]
dists ps = concat $ dists' $ zip [0..] ps
  where
    dists' [] = []
    dists' ((i, p):ps) = map (\(j, q) -> (dist2 p q, i, j)) ps : dists' ps

--------------------------------------------------------------------------------

data UnionFind = UnionFind {
  size :: Int
, ids  :: V.Vector Int
, szs  :: V.Vector Int
} deriving Show

changeId :: Int -> Int -> UnionFind -> UnionFind
changeId pos id (UnionFind size ids szs) = UnionFind size (ids V.// [(pos, id)]) szs

changeSz :: Int -> Int -> UnionFind -> UnionFind
changeSz pos id (UnionFind size ids szs) = UnionFind size ids $ szs V.// [(pos, id)]

createUF :: Int -> UnionFind
createUF n = UnionFind n (V.fromList [0..n - 1]) $ V.fromList $ replicate n 1

find :: UnionFind -> Int -> (UnionFind, Int)
find uf x | ids uf V.! x == x = (uf, x)
          | otherwise         = (uf'', x')
  where
    (uf', x') = find uf $ ids uf V.! x
    uf''      = changeId x x' uf'

union :: UnionFind -> Int -> Int -> (UnionFind, Bool)
union uf a b | a' == b'  = (uf'', False)
             | sza < szb = flip (,) True $ changeId a' b' $ changeSz b' (sza + szb) uf''
             | otherwise = flip (,) True $ changeId b' a' $ changeSz a' (sza + szb) uf''
  where
    (uf', a')  = find uf a
    (uf'', b') = find uf' b
    sza        = szs uf'' V.! a'
    szb        = szs uf'' V.! b'

--------------------------------------------------------------------------------

task1 :: [Point] -> Int
task1 ps = (*) (-1) $ product $ take 3 $ sort $ map (* (-1)) $ ss
  where
    ds  = take 1000 $ sort $ dists ps
    uf  = createUF $ length ps
    uf' = foldl (\uf (_, i, j) -> fst $ union uf i j) uf ds
    ss  = [szs uf' V.! id | (p, id) <- zip [0..] $ V.toList $ ids uf', p == id]

task2 ps = product $ map ((\(x, _, _) -> x) . (ps !!)) [pi, pj]
  where
    (pi, pj) = apply (length ps - 1) uf ds
    ds = sort $ dists ps
    uf = createUF $ length ps

    apply :: Int -> UnionFind -> [Point] -> (Int, Int)
    apply x uf []             = (-1, -1)
    apply x uf ((_, i, j):as) | x' == 0   = (i, j)
                              | otherwise = apply x' uf' as
      where
        (uf', joined) = union uf i j
        x'            = if joined then x - 1 else x

main :: IO ()
main = do
  input <- flip fmap getContents $ map parse . lines
  putStr "Task 1: "
  print $ task1 input
  putStr "Task 2: "
  print $ task2 input

