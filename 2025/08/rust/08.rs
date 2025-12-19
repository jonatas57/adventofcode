use std::io;
use std::collections::HashSet;

struct Dsu {
  id: Vec<usize>,
  sz: Vec<usize>,
}

impl Dsu {
  fn new(n: usize) -> Self {
    Dsu {
      id: (0..n).collect(),
      sz: vec![1; n],
    }
  }

  fn find(&mut self, p: usize) -> usize {
    if self.id[p] == p {
      p
    }
    else {
      self.id[p] = self.find(self.id[p]);
      self.id[p]
    }
  }

  fn union(&mut self, p: usize, q: usize) -> bool {
    let a = self.find(p);
    let b = self.find(q);
    if a == b {
      return false;
    }
    if self.sz[a] < self.sz[b] {
      self.id[a] = b;
      self.sz[b] += self.sz[a];
    }
    else {
      self.id[b] = a;
      self.sz[a] += self.sz[b];
    }
    true
  }
}

fn dist2(a: &(usize, usize, usize), b: &(usize, usize, usize)) -> usize {
  let dx = a.0 as isize - b.0 as isize;
  let dy = a.1 as isize - b.1 as isize;
  let dz = a.2 as isize - b.2 as isize;
  (dx * dx + dy * dy + dz * dz) as usize
}

fn task1(input: &Vec<(usize, usize, usize)>) -> usize {
  let n = input.len();
  let mut dsu = Dsu::new(n);
  let mut edges = vec![];
  for i in 0..n {
    for j in i + 1..n {
      let d2 = dist2(&input[i], &input[j]);
      edges.push((d2, i, j));
    }
  }
  edges.sort_by_key(|e| e.0);
  for i in 0..1000 {
    let (_, u, v) = edges[i];
    dsu.union(u, v);
  }
  let mut cs = HashSet::new();
  for i in 0..n {
    let root = dsu.find(i);
    cs.insert((dsu.sz[root], root));
  }
  let mut cs = cs.into_iter().collect::<Vec<(usize, usize)>>();
  cs.sort_by_key(|c| -(c.0 as isize));
  cs[0].0 * cs[1].0 * cs[2].0
}

fn task2(input: &Vec<(usize, usize, usize)>) -> usize {
  let n = input.len();
  let mut dsu = Dsu::new(n);
  let mut edges = vec![];
  for i in 0..n {
    for j in i + 1..n {
      let d2 = dist2(&input[i], &input[j]);
      edges.push((d2, i, j));
    }
  }
  edges.sort_by_key(|e| e.0);
  let mut size = n - 1;
  for (_, u, v) in edges {
    if dsu.union(u, v) {
      size -= 1;
      if size == 0 {
        return input[u].0 * input[v].0;
      }
    }
  }
  0
}

fn main() {
  let mut input = vec![];
  let mut line = String::new();
  while io::stdin().read_line(&mut line).unwrap() > 0 {
    let nums = line.trim().split(',').map(|x| x.parse::<usize>().unwrap()).collect::<Vec<usize>>();
    input.push((nums[0], nums[1], nums[2]));
    line.clear();
  }
  println!("Task 1: {}", task1(&input));
  println!("Task 2: {}", task2(&input));
}
