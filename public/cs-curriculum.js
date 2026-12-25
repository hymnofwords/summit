// The computer science track: every planned topic, following the areas of the ACM/IEEE-CS/AAAI curriculum CS2023.
// A topic counts as written once the library holds an article with its ID. IDs never change after writing.

const list = (code, titles, from = 1) => titles.map((title, i) => ({ id: `${code}-${String(i + from).padStart(2, '0')}`, title }));

export const CS_FAMILIES = [
  { id: 'sys', name: 'Systems' },
  { id: 'soft', name: 'Software' },
  { id: 'theory', name: 'Theory & intelligence' },
  { id: 'crypto', name: 'Cryptography' },
  { id: 'people', name: 'Security' }
];

// code, family, one-line description, topics
export const CS_SUBJECTS = [
  ['ARC', 'sys', 'From bits and logic gates to the processor and its memory.', list('ARC', [
    'How a computer represents data', 'Logic gates and digital circuits', 'Inside the processor: the instruction cycle',
    'Instruction sets and assembly language', 'Pipelining and branch prediction', 'The memory hierarchy and caches',
    'Input, output, interrupts and buses', 'Many cores, SIMD and GPUs'])],
  ['OS', 'sys', 'The program that shares one machine between all the others.', list('OS', [
    'What an operating system does', 'Processes and threads', 'CPU scheduling', 'Synchronisation: locks, semaphores, monitors',
    'Deadlock', 'Memory management and paging', 'Virtual memory and page replacement', 'File systems and storage',
    'Virtual machines and containers'])],
  ['NET', 'sys', 'How a message crosses the world and arrives whole.', list('NET', [
    'How the internet works: layers and packets', 'Links: Ethernet, Wi-Fi and switching', 'IP addresses and subnets',
    'Routing', 'Transport: UDP and TCP', 'Congestion control', 'Names: the Domain Name System', 'The web: HTTP',
    'Sockets and network programming'])],
  ['DIS', 'sys', 'Many machines and many cores doing one job.', list('DIS', [
    'Parallelism, speed-up and Amdahl’s law', 'Parallel algorithms', 'What makes distributed systems hard',
    'Time, clocks and ordering', 'Replication and consistency', 'Consensus: Raft and Paxos',
    'Partitioning and consistent hashing', 'Processing big data: MapReduce and streams'])],
  ['DB', 'soft', 'Keeping data safe, consistent and quick to find.', list('DB', [
    'The relational model and SQL', 'Joins, grouping and subqueries', 'Designing tables: keys and normal forms',
    'Indexes and B-trees', 'Transactions and ACID', 'Concurrency control and recovery', 'How a query is run and optimised',
    'Beyond tables: key-value, document and graph stores', 'Search engines and the inverted index'])],
  ['SE', 'soft', 'Building software that other people can trust and change.', list('SE', [
    'Version control with Git', 'Requirements and design', 'Writing code others can read', 'Testing',
    'Design principles and patterns', 'Software architecture', 'Build, delivery and operations', 'Working as a team'])],
  ['PL', 'soft', 'Why languages differ, and what each idea buys you.', list('PL', [
    'Paradigms: ways of thinking in code', 'Types and type systems', 'Names, scope and closures',
    'Memory: stack, heap and garbage collection', 'Functional programming', 'Objects and polymorphism', 'Concurrency models'])],
  ['CMP', 'soft', 'How source code becomes something a machine runs.', list('CMP', [
    'What a compiler does, stage by stage', 'Lexing: from characters to tokens', 'Parsing: from tokens to trees',
    'Meaning: names and type checking', 'Intermediate code and optimisation', 'Code generation, interpreters and virtual machines'])],
  ['TOC', 'theory', 'What can be computed at all, and at what cost.', list('TOC', [
    'Finite automata and regular languages', 'Context-free grammars', 'Turing machines', 'Decidability and the halting problem',
    'P, NP and NP-completeness', 'Space, randomness and other complexity classes', 'Logic for computer science'])],
  ['AI', 'theory', 'Programs that search, learn from data and make decisions.', list('AI', [
    'Machine learning from the start: nearest neighbours', 'Search and planning', 'Knowledge, logic and uncertainty',
    'Regression and classification', 'Trees, forests and boosting', 'Neural networks', 'Deep learning: images and sequences',
    'Transformers and language models', 'Unsupervised learning', 'Reinforcement learning'])],
  ['GFX', 'theory', 'Turning numbers into pictures.', list('GFX', [
    'Pixels, colour and images', 'Drawing lines and triangles', 'Transforms and cameras', 'Lighting and shading', 'Ray tracing'])],
  ['CRY', 'crypto', 'What secrecy means, how ciphers were broken, and the ideas and mathematics everything else stands on.', list('CRY', [
    'The language of cryptography', 'Classical ciphers and how they fell', 'Perfect secrecy and information', 'How strong is strong enough?', 'Building blocks and protocols', 'The mathematics of secrets', 'Primes, factoring and discrete logarithms', 'Politics, law and the people'])],
  ['SYM', 'crypto', 'Shared-key encryption: streams, blocks, the modes that join them, and how they are designed and broken.', list('SYM', [
    'Stream ciphers and shift registers', 'DES: the cipher that taught the world', 'AES: the cipher you use every day', 'Modes of operation', 'Authenticated encryption', 'Designing a block cipher', 'Breaking block ciphers', 'Encrypting more than once', 'Museum of block ciphers', 'Museum of stream ciphers I: shift registers', 'Museum of stream ciphers II: RC4 and beyond'])],
  ['HSH', 'crypto', 'Fingerprints, seals and the unpredictable numbers that every key depends on.', list('HSH', [
    'Hash functions', 'Inside hash functions', 'Message authentication codes', 'Randomness and derived keys', 'Museum of hash functions'])],
  ['PUB', 'crypto', 'Agreeing on secrets in the open, signing, and preparing for quantum computers.', list('PUB', [
    'Diffie–Hellman key exchange', 'RSA', 'Elliptic curves', 'Encrypting to a public key', 'Digital signatures', 'Post-quantum cryptography', 'Other public-key systems', 'Signatures with special powers', 'Museum of signatures and identification'])],
  ['KEY', 'crypto', 'How real systems use the tools: certificates, TLS, messaging, logins and hardware.', list('KEY', [
    'The life of a key', 'Authentication and key-exchange protocols', 'Certificates and public-key infrastructure', 'TLS and secure channels', 'Secure e-mail and messaging', 'Passwords, passkeys and pairing', 'Hardware and side channels', 'Kerberos and the systems of the 1990s', 'Using cryptography well'])],
  ['ADV', 'crypto', 'Proving without showing, computing without seeing, voting, digital cash and blockchains.', list('ADV', [
    'Commitments, coins and cards', 'Sharing secrets', 'Zero-knowledge proofs', 'Proving that a program ran: zk-SNARKs', 'Computing together without sharing', 'Computing on encrypted data', 'Anonymity, elections and digital cash', 'Consensus and cryptocurrency'])],
  ['SEC', 'people', 'Threats, defences and safe habits.', [
    ...list('SEC', ['Security thinking and threat models', 'Risk, frameworks and governance', 'Law, ethics and privacy', 'People as the target', 'Identity and access management', 'Networks: attacker and defender', 'Web application security', 'Memory safety', 'Network and system defence', 'Wireless security', 'Building secure software', 'Ethical hacking and penetration testing', 'Tools of the trade', 'Threat intelligence and vulnerabilities', 'Malware', 'Incident response', 'Digital forensics', 'Anonymity, Tor and surveillance'])]]
];

// Data structures the competitive programming topics did not yet cover in depth. They join the DS subject.
export const CS_EXTRA = [['DS', list('DS', [
  'Hash tables from the inside', 'Balanced trees and B-trees in detail', 'Probabilistic structures: Bloom filters and friends'], 20)]];
