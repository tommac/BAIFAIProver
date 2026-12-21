"""A compact paper-first edition of the recorded seed calculation."""
from pathlib import Path
import manual

NAVY = '#143148'
TEAL = '#08675F'
MUTED = '#49647A'
FAINT = '#EDF4F6'
GOLD = '#F9E5B3'


def build(record: Path, dest: Path):
    from reportlab.pdfgen.canvas import Canvas
    from reportlab.lib.colors import HexColor
    from reportlab.lib.utils import simpleSplit

    manual.audit(record, 300, manual.DEFAULT_SEED)
    if dest.exists():
        raise ValueError(f'file exists: {dest}')
    dest.parent.mkdir(parents=True, exist_ok=True)
    c = Canvas(str(dest), pagesize=(612,792), invariant=True, pageCompression=1)
    c.setTitle('BAIFAIProver | Check a compiler calculation on paper')
    c.setAuthor('BAIFAIProver')
    def text(x,y,s,size=10,font='Helvetica',color=NAVY):
        if c.stringWidth(s,font,size)+x > 584:
            raise ValueError(f'line overflow {s}')
        c.setFillColor(HexColor(color))
        c.setFont(font,size)
        c.drawString(x,y,s)
    def rect(x,y,w,h,col):
        c.setFillColor(HexColor(col))
        c.rect(x,y,w,h,stroke=0,fill=1)
    def para(y,s,x=42,w=526,size=11):
        for line in simpleSplit(s,'Helvetica',size,w):
            text(x,y,line,size)
            y-=size+4
        return y
    def head(n,title,caption):
        rect(0,781,612,11,TEAL)
        text(42,747,'BAIFAIProver',13,'Helvetica-Bold')
        text(392,748,'COMPILER  /  PAPER AUDIT     01',9,'Helvetica-Bold',TEAL)
        text(42,702,title,25,'Helvetica-Bold')
        text(42,679,caption,11,'Helvetica',MUTED)
        rect(42,46,528,1,TEAL)
        text(42,28,'BAIFAI v2     /     92054d7     /     bin.uleb128 (300)',9,'Courier',MUTED)
        text(511,28,f'0{n}   /   04',9,'Helvetica-Bold',TEAL)
    def label(y,s):
        text(42,y,s,13,'Helvetica-Bold',TEAL)
    head(1,'Check a compiler calculation on paper','One real compiler routine, two nested calls and every intermediate step.')
    rect(42,555,528,97,FAINT)
    for x,h,b in [(60,'INPUT  /  DECIMAL','300'),(243,'RESULT  /  HEX','AC 02'),(423,'VM STEPS','37')]:
        text(x,622,h,9,'Helvetica-Bold',TEAL)
        text(x,576,b,31,'Courier-Bold')
    label(521,'What the compiler has to do')
    para(497,'BAIFAI stores counts and indexes in groups of seven bits. Each group occupies a byte. Its high bit says whether another group follows. The lowest group comes first. Check the exact operation below using division, remainders and the byte table on page 2.')
    label(425,'Work the two passes')
    for j,values in enumerate([['Pass','Remaining','Quotient','Remainder','Byte emitted'],['1','300','2','44','44 + 128 = 172  (AC)'],['2','2','0','2','2           (02)']]):
        y=389-j*30
        if j==0:rect(42,y-10,528,28,NAVY)
        if j==2:rect(42,y-10,528,28,FAINT)
        for x,s in zip([54,109,213,297,407],values):
            text(x,y,s,10,'Courier' if j else 'Helvetica-Bold',NAVY if j else '#FFFFFF')
    para(293,'Divide 300 by 128. The quotient is 2, so set the high bit on the first byte. The next quotient is zero, so the second byte ends the number. Read the bytes back by removing the first flag and multiplying the next group by 128.')
    rect(42,206,528,31,GOLD)
    text(57,216,'(172 - 128) + 128 x 2 = 300',12,'Courier-Bold')
    label(174,'How to challenge the evidence')
    para(150,'Page 2 reproduces the relevant bytes of the archived compiler. Compare them with the operations on page 3, then use the checks on page 4. This extract proves a calculation conditional on the printed code. The complete edition includes the full seed and source correspondence for checking that the extract belongs to the compiler.')
    text(42,72,'Archived revision   92054d7585a73d4b097bd2fd422bffffcf3c63d6',9,'Courier',MUTED)
    c.showPage()
    head(2,'Locate the two functions','Absolute decimal offsets at left. Each byte is a pair of hexadecimal digits.')
    seed=(record/'compiler.bf').read_bytes()
    y=651
    for title,start,end in [('Lookup table   /   X4',12952,13208),('Helper   /   bin.u8',60216,60316),
                            ('Encoder   /   bin.uleb128',118354,118592)]:
        label(y,title)
        y-=20
        for i in range(start,end,24):
            text(47,y,f'{i:06d}',9,'Courier-Bold',TEAL)
            text(96,y,seed[i:min(end,i+24)].hex(' '),9.5,'Courier')
            y-=12.8
        y-=9
    label(y-4,'Check the boundaries')
    y=para(y-26,'At each function start, read 32 identifier bytes, then four little-endian length bytes. The helper length is 64 and the encoder length is 202. Both calls contain the helper identifier, beginning three bytes after the call instruction.', size=10)
    para(y-7,'The table starts at offset 12952. Count from zero. Byte 172 is at 13124, and byte 2 is at 12954. A slice includes the first index and excludes the second.',size=10)
    c.showPage()
    head(3,'Read every step','F marks a counted instruction or terminator. Other rows record control and checks.')
    rows=(record/'trace'/'000001.txt').read_text().splitlines()
    for j,row in enumerate(rows):
        y=650-11.32*j
        if j%2==0:rect(42,y-2.6,528,11.32,FAINT)
        if j+1 in (9,14,26,32,48):rect(42,y-2.6,528,11.32,GOLD)
        text(48,y,f'{j+1:02d}',9,'Courier-Bold',TEAL)
        text(80,y,row.split(' ',1)[1],9.25,'Courier')
    c.showPage()
    head(4,'Reconcile the trace','Keep a register list for each active function. Restart it on each ENTER.')
    blocks=[
      ('01    Read the operands','The first number after F is the byte offset. In an instruction the first byte gives the destination register and the next gives the operation. Operand tags 03, 04, 06 and 07 select a signed literal, argument, block slot and register. For example, 05 19 07 02 03 ff 00 at 118446 computes register 2 AND 127 into register 5.'),
      ('02    Follow the loop','Rows 3-5 mask to the low 32 bits and set up the empty prefix and rank 6. Rows 6-13 take the low seven bits and shift right by seven. The quotient 2 selects block 2. Row 14 sets the continuation bit. Rows 26-28 append the byte and reduce the rank.'),
      ('03    Follow both helper calls','Xn@r means n bytes defined at row r. In rows 16-24 and 38-46 the helper loads the table, masks its argument with 255 and takes a one-byte slice. The successful tag 1 passes that byte to block 2. BIND places each return value in the waiting caller.'),
      ('04    Check termination','Rows 29-36 copy the next block arguments simultaneously. The rank check is 0 <= 5 < 6. The quotient is zero, so branch to block 3. Row 48 concatenates the two bytes. Verify the last three rows return exactly that sequence.'),
      ('05    Count the work','Count 3 entry steps, two groups of 7 header steps, 5 continuing steps, 3 final steps and two helper calls with 6 steps each. This gives 37 counted steps plus 14 administrative rows. No contract steps occur.'),
      ('06    Try a wrong result','Replace 172 with 173 at row 14. The low seven bits would be 45. That contradicts row 9 and decodes to 301. A complete audit also checks the chosen target on each branch, every table index, the register bindings and the absence of skipped steps.')]
    y=642
    for title,body in blocks:
        label(y,title)
        y=para(y-20,body,size=10.5)-21
    if y < 37:
        raise ValueError('page too long')
    c.save()
    print(dest)
