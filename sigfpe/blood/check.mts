import { spawnSync } from 'node:child_process';
import { resolve, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
const here = dirname(fileURLToPath(import.meta.url));
const blood = resolve(process.argv[2] ?? '../darwin/blood/sigfpe');
const lang = resolve(process.argv[3] ?? `${here}/../${process.platform}/lang`);
const workloads: Record<string, { args: string[]; repeat: number }> = {
  'free-trace': { args: ['2048','-1024','33','17'], repeat: 20_000_000 },
  'series-composition': { args: ['43','-23','17','19'], repeat: 5_000_000 },
  'circular-blur': { args: ['220','23','132','212','0'], repeat: 20_000_000 },
  'weighted-dictionary': { args: ['135','-128','27','79','1','1'], repeat: 20_000_000 },
  'flag-flow': { args: ['65536','32768','-127','0','1','0'], repeat: 20_000_000 },
  'running-totals': { args: ['1','2','3','4'], repeat: 20_000_000 },
  'weather-paths': { args: ['35','90','70','40','30','60','20','70'], repeat: 3_000_000 },
};
let seed = 42;
function randomWord() { seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0; return seed % 201 - 100; }
function run(path: string, args: readonly string[]) {
  const result = spawnSync(path, args, {timeout: 20_000, encoding: 'utf8'});
  if (result.error || result.signal) throw new Error(`${path}: ${result.error ?? result.signal}`);
  return [result.status, result.stdout, result.stderr];
}
let passed = 0;
for (const [name, {args, repeat}] of Object.entries(workloads)) {
  const cases = [args, [...args,'--repeat','3'], [...args,'--repeat','17'],args.slice(0,-1), [...args,'--repeat','0'], [...args,'--repeat','+2'], [...args,'--repeat',String(repeat)]];
  for (let i = 0; i < 10; i++) {
    const x = args.map(() => randomWord());
    if (name === 'circular-blur') x[4] = i % 4;
    if (name === 'weighted-dictionary') {x[4] = (i >> 1) % 2; x[5] = i % 2;}
    if (name === 'flag-flow') x[5] = i % 2;
    if (name === 'running-totals') x[3] = i - 2;
    cases.push([...x.map(String),'--repeat',String(i+1)]);
  }
  if (name !== 'weather-paths') cases.push(['-9223372036854775808','9223372036854775807', ...args.slice(2),'--repeat','3']);
  for (const argv of cases) {
    const expected = run(resolve(lang,name),argv);
    const actual = run(blood,[name,...argv]);
    if (JSON.stringify(expected) !== JSON.stringify(actual)) throw new Error(JSON.stringify({name,argv,expected,actual}));
    passed++;
  }
}
console.log(`${passed} matched observations`);
