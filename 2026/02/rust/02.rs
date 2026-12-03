use std::io;

fn task1(input: &String) -> i32 {
  let mut waypoints = "oygbvr".chars().cycle();
  let mut ans = 0;
  for c in input.chars() {
    ans += 1;
    while c != waypoints.nth(0).unwrap() {
      ans += 1;
    }
  }
  ans
}

fn task2(input: &String) -> i32 {
  let ord = "rvbgyo";
  let mut ordered = input.chars().collect::<Vec<char>>();
  ordered.sort_by(|a, b| ord.find(*a).unwrap().cmp(&ord.find(*b).unwrap()));
  let input2 = ordered.into_iter().collect::<String>();
  task1(&input2)
}

fn main() {
  let mut input = String::new();
  io::stdin().read_line(&mut input).unwrap();
  input = input.trim().to_string();
  println!("Task 1: {}", task1(&input));
  println!("Task 2: {}", task2(&input));
}

