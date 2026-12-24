// Reuse the upstream benchmark's streams and shuffle, not a new key generator.
#[path = "../rust/random.rs"]
#[allow(dead_code)]
mod random;

mod parallel_setup {
    pub struct ParallelSetup;
    impl ParallelSetup {
        // The upstream shuffle documents that serial and parallel draws match.
        pub fn spreads(_: usize) -> bool {
            false
        }
        pub fn permute<T>(_: Vec<T>, _: &[usize]) -> Vec<T> {
            unreachable!()
        }
    }
}

use random::{RandomStream, SeededRng};
use std::{
    env,
    fs::{self, File},
    io::{self, BufWriter, Write},
    path::Path,
};

fn words(path: &Path, values: impl IntoIterator<Item = u64>) -> io::Result<()> {
    let mut out = BufWriter::new(File::create(path)?);
    for word in values {
        out.write_all(&word.to_le_bytes())?;
    }
    out.flush()
}

fn main() -> io::Result<()> {
    let args: Vec<_> = env::args_os().collect();
    assert_eq!(args.len(), 3, "fixtures BINDINGS OUTPUT_DIR");
    // For the six one-map operations in this comparison, budget = size.
    let n: usize = args[1].to_str().unwrap().parse().unwrap();
    assert!(n > 0 && n <= (u64::MAX / 2) as usize);
    let dir = Path::new(&args[2]);
    fs::create_dir_all(dir)?;
    let mut present: Vec<_> = (0..n as u64).map(|i| SeededRng::mix(2 * i)).collect();
    SeededRng::new(RandomStream::InsertionOrder).shuffle(&mut present);
    let mut entries: Vec<_> = present.iter().copied().zip(0..).collect();
    words(
        &dir.join("random-insert.bin"),
        entries.iter().flat_map(|&(k, v)| [k, v]),
    )?;
    words(&dir.join("observe-all.bin"), present.iter().copied())?;
    entries.sort_unstable_by_key(|&(key, _)| key);
    words(
        &dir.join("sequential-insert.bin"),
        entries.iter().flat_map(|&(k, v)| [k, v]),
    )?;
    let mut hit = SeededRng::new(RandomStream::LookupOrder);
    words(&dir.join("hit.bin"), (0..n).map(|_| present[hit.below(n)]))?;
    let mut miss = SeededRng::new(RandomStream::LookupOrder);
    words(
        &dir.join("miss.bin"),
        (0..n).map(|_| SeededRng::mix(2 * miss.below(n) as u64 + 1)),
    )?;
    Ok(())
}
