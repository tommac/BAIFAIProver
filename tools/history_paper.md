# BAIFAI Git history on paper

This supplement preserves every reachable commit, tree and blob. Start with a trusted full tip ID obtained independently. Compare it to the tip on the contents page. Without that comparison you can check internal consistency only. Git identity alone establishes neither authorship nor program correctness.

## Find any file

The contents page maps each commit to a root and its parents. The object inventory is sorted by full Git ID. An O-number always denotes the same object, even if many snapshots share it. The paths section lists the commit number, blob number, file mode and quoted path. Find the blob in the inventory and turn to its octet pages. These page numbers run continuously across 04-octets volumes. The first 200 are in volume 001.

## Read the original bytes

Every object starts on a new page. Check its header against the inventory. The left column is a decimal offset within that object. The remaining digits are hex, two per byte. Ignore the spaces between four-byte groups. Read left to right, top to bottom. A full row is 44 bytes. Full pages advance by 2288 bytes. The first offset is zero. Count the bytes against the header before moving on. A zero-byte object has a header alone.

Do not insert line breaks at printed row or page boundaries. Hex 00 is a zero byte, 0a a line feed, 0d a carriage return and 20 a space. ASCII digits occupy 30-39, capitals 41-5a and lowercase letters 61-7a. Retain all bytes, including final newlines and non-ASCII text. Binary files follow the same rule.

## Check the history

For each commit read its first line, the ASCII word tree, a space and a 40-digit ID. Compare that root with the index. Read each parent line the same way, in order. Follow every parent to a commit without parents. Count each reachable object once. Check that all indexed commits are reached. The author, dates, message and any additional headers are part of the commit bytes too.

Read each tree entry as an ASCII mode in octal, one space, the filename bytes up to 00, then exactly 20 raw bytes. Render these last bytes as 40 hex digits to look up the next object. Mode 40000 leads into another tree. Modes 100644 and 100755 identify ordinary and executable files. Join directory names with slash. Repeat until the tree ends. Check each path, mode and blob against the printed snapshot. No entry should be missing or repeated. The object inventory must equal the set reached this way.

Compare a commit with each parent by path. A path on one side only was added or removed. For common paths compare both mode and file bytes. For a root use an empty predecessor. A repeated object number refers to identical printed bytes. The full octet pages settle any issue with whitespace, long lines or binary content.

## Check Git IDs by hand

For each object prepend its ASCII kind (commit, tree or blob), a single space, its decimal byte length without leading zeros and one 00 byte. Count only the raw object bytes in that length. For an empty blob the complete input is 62 6c 6f 62 20 30 00. Its Git SHA-1 is e69de29bb2d1d6434b8b29ae775ad8c2e48c5391.

Use the standard SHA-1 computation below for this Git object format. All values in the round table and initial state are hexadecimal. Use unsigned 32-bit words, discard carry above bit 31 and keep complements within 32 bits. R(n,x) rotates x left n places. AND, OR, XOR and NOT act independently on each bit.

1. Let L be the bit length of the entire prefixed input. Append 80 hex, then zero bytes until the byte length is 56 modulo 64. Append L as an eight-byte big-endian integer. Process successive 64-byte blocks.

2. Start H0 through H4 at 67452301 efcdab89 98badcfe 10325476 c3d2e1f0. For each block, read W[0] through W[15] as big-endian groups of four bytes. For i from 16 through 79 set W[i] = R(1, W[i-3] XOR W[i-8] XOR W[i-14] XOR W[i-16]).

3. Copy H0 through H4 to a,b,c,d,e. For i from 0 through 79 use the indicated F and K.
Rounds 00-19 use (b AND c) OR ((NOT b) AND d) with 5a827999.
Rounds 20-39 use b XOR c XOR d with 6ed9eba1.
Rounds 40-59 use (b AND c) OR (b AND d) OR (c AND d) with 8f1bbcdc.
Rounds 60-79 use b XOR c XOR d with ca62c1d6.

4. Compute t = R(5,a) + F + e + K + W[i]. Simultaneously replace (a,b,c,d,e) by (t,a,R(30,b),c,d). After all 80 rounds add the five working values to the corresponding H words. Carry those updated H words into the next block.

5. After the last block write H0 through H4 in order as eight hex digits each, retaining leading zeros. Compare all 40 digits with the inventory and each reference. A partial audit establishes only the objects actually checked.

## Optional electronic comparison

From the companion root, run python3 tools/history_paper.py output/history-latest --out output/paper-history. To compare the entire edition, replace --out with --check and give the existing directory. The default tip is 2184a5460c33cbfae1d86293f8a9c310427fb6c0. For another complete history supply --tip followed by its full independently known Git SHA-1.
