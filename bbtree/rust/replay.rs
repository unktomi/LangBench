use bbtree::unsync::BBTreeMap as BTreeMap;
use std::{env, fs};
#[global_allocator]
static GLOBAL: mimalloc::MiMalloc = mimalloc::MiMalloc;
fn probe(tree: &BTreeMap<u64, u64>, path: &str) -> (u64, u64) {
    let b = fs::read(path).unwrap();
    assert_eq!(b.len() % 8, 0);
    b.chunks_exact(8).fold((0u64, 0u64), |(h, s), c| {
        match tree.get(&u64::from_le_bytes(c.try_into().unwrap())) {
            Some(v) => (h.wrapping_add(1), s.wrapping_add(*v)),
            None => (h, s),
        }
    })
}
fn main() {
    let a: Vec<_> = env::args().collect();
    assert_eq!(a.len(), 4);
    assert_eq!(a[2], "all");
    let p: u64 = a[3].parse().unwrap();
    let dir = &a[1];
    let b = fs::read(format!("{dir}/bindings.bin")).unwrap();
    assert_eq!(b.len() % 16, 0);
    let mut tree = BTreeMap::new();
    for c in b.chunks_exact(16) {
        tree.insert(
            u64::from_le_bytes(c[..8].try_into().unwrap()),
            u64::from_le_bytes(c[8..].try_into().unwrap()),
        );
    }
    let checksum = tree.iter().fold(0u64, |s, (k, v)| s.wrapping_add(k ^ v));
    let (h, hs) = probe(&tree, &format!("{dir}/hit.bin"));
    let (m, ms) = probe(&tree, &format!("{dir}/miss.bin"));
    println!(
        "insert {} 0\niterate {p} {}\nhit {} {}\nmiss {} {}",
        (tree.len() as u64).wrapping_mul(p),
        checksum.wrapping_mul(p),
        h.wrapping_mul(p),
        hs.wrapping_mul(p),
        m.wrapping_mul(p),
        ms.wrapping_mul(p)
    );
}
