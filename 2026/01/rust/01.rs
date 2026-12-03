use std::io;
use std::collections::BTreeMap;
use std::io::Read;

fn task1(input: &Vec<i32>) -> i32 {
  let mut freq = BTreeMap::new();
  for x in input {
    *freq.entry(x).or_insert(0) += 1;
  }
  let mut cnts = vec![];
  for (x, count) in freq {
    cnts.push((count, x));
  }
  cnts.sort();
  cnts.iter().rev().take(3).map(|(_, x)| *x).product::<i32>()
}

fn task2(input: &Vec<i32>) -> i32 {
  let mut freq = BTreeMap::new();
  for x in input {
    *freq.entry(x).or_insert(0) += 1;
  }
  let mut cnts = vec![];
  for (x, count) in freq {
    cnts.push((count, x));
  }
  cnts.sort();
  cnts.iter().take(3).map(|(_, x)| *x).product::<i32>()
}

fn main() {
  let mut lines = String::new();
  io::stdin().read_to_string(&mut lines).unwrap();
  let input = lines.lines().map(|x| x.parse().unwrap()).collect();
  println!("Task 1: {}", task1(&input));
  println!("Task 2: {}", task2(&input));
}
