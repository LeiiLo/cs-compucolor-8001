"""A small assembler for this project's sources, which are written for SB-Assembler, as far as they
use its language.

    python3 tools/asm.py game/cave1.asm out.bin out.json        run in m100/

out.bin is the program from its first byte; out.json has the address or value of each name.
"""
import json
import re
import sys
from pathlib import Path

REG = {r: i for i, r in enumerate('bcdehlma')}
PAIR = {'b': 0, 'bc': 0, 'd': 1, 'de': 1, 'h': 2, 'hl': 2, 'sp': 3, 'psw': 3}
PLAIN = dict(nop=0x00, rlc=0x07, rrc=0x0F, ral=0x17, rar=0x1F, daa=0x27, cma=0x2F, stc=0x37, cmc=0x3F, hlt=0x76, ret=0xC9, xthl=0xE3, pchl=0xE9, xchg=0xEB, di=0xF3,
             sphl=0xF9, ei=0xFB, rim=0x20, sim=0x30, rnz=0xC0, rz=0xC8, rnc=0xD0, rc=0xD8, rpo=0xE0, rpe=0xE8, rp=0xF0, rm=0xF8)
WORD = dict(jmp=0xC3, call=0xCD, shld=0x22, lhld=0x2A, sta=0x32, lda=0x3A, jnz=0xC2, jz=0xCA, jnc=0xD2, jc=0xDA, jpo=0xE2, jpe=0xEA, jp=0xF2, jm=0xFA,
            cnz=0xC4, cz=0xCC, cnc=0xD4, cc=0xDC, cpo=0xE4, cpe=0xEC, cp=0xF4, cm=0xFC)
BYTE = {'adi': 0xC6, 'aci': 0xCE, 'sui': 0xD6, 'sbi': 0xDE, 'ani': 0xE6, 'xri': 0xEE, 'ori': 0xF6, 'cpi': 0xFE, 'in': 0xDB, 'out': 0xD3}
SUMS = {n: 0x80 + 8 * i for i, n in enumerate(('add', 'adc', 'sub', 'sbb', 'ana', 'xra', 'ora', 'cmp'))}
PAIRS = dict(dad=0x09, inx=0x03, dcx=0x0B, push=0xC5, pop=0xC1, ldax=0x0A, stax=0x02)
TOKEN = re.compile(r"\s*(\$[0-9a-fA-F]+|%[01]+|\d+|'.'?|[A-Za-z_][\w.]*|\*|[-+/&|^<>=])")


class Unknown(Exception):
    pass


def split(text, at=','):
    """At commas that are not in quotes."""
    out, quote = [''], None
    for c in text:
        if quote:
            quote = None if c == quote else quote
        elif c == '"':
            quote = c
        elif c == at:
            out.append('')
            continue
        out[-1] += c
    return [o.strip() for o in out]


class Assembler:
    def __init__(self):
        self.names, self.macros = {}, {}
        self.code, self.refs, self.collecting = {}, set(), False
        self.lines = {}

    def value(self, text):
        """From left to right, as SB-Assembler does it. * is a place where a value is due, else times."""
        tokens, at = [], 0
        text = text.strip()
        if text[0] in '#/':                        # the lower byte, or the upper one
            return self.value(text[1:]) >> 8 * (text[0] == '/') & 255
        while at < len(text):
            m = TOKEN.match(text, at)
            if not m:
                raise SyntaxError(f'{self.where}: {text!r}')
            tokens.append(m[1])
            at = m.end()
        i = 0

        def one():
            nonlocal i
            t = tokens[i]
            i += 1
            if t == '-':
                return -one()
            if t == '*':
                return self.pc
            if t[0] == '$':
                return int(t[1:], 16)
            if t[0] == '%':
                return int(t[1:], 2)
            if t[0] == "'":
                return ord(t[1])
            if t.isdigit():
                return int(t)
            if self.collecting and not t[0].isdigit():
                self.refs.add(t.lower())
            if t.lower() in self.names:
                return self.names[t.lower()]
            raise Unknown(t)
        total = one()
        while i < len(tokens):
            op = tokens[i]
            i += 1
            b = one()
            total = {'+': lambda: total + b, '-': lambda: total - b, '*': lambda: total * b, '/': lambda: total // b, '&': lambda: total & b, '|': lambda: total | b,
                     '^': lambda: total ^ b, '<': lambda: -int(total < b), '>': lambda: -int(total > b), '=': lambda: -int(total == b)}[op]()
        return total

    def number(self, text):
        try:
            return self.value(text)
        except Unknown as e:
            if self.last:
                raise SyntaxError(f'{self.where}: no {e}') from None
            return 0

    def assemble(self, file):
        before = None
        for self.turn in range(12):
            self.last = self.turn and before == self.names
            before, self.image, self.pc, self.writing, self.macros = dict(self.names), {}, 0, True, {}
            self.code, self.refs, self.collecting = {}, set(), False
            self.lines = {}
            self.defined = set()
            self.depth, self.where, self.record, self.start = [], '', None, None
            self.file(file)
            if self.last:
                break
        else:
            raise SystemExit('names do not come to rest')
        low, high = min(self.image), max(self.image)
        return low, bytes(self.image.get(a, 0) for a in range(low, high + 1))

    def file(self, name):
        for n, line in enumerate(Path(name).read_text(encoding='latin1').split('\n'), 1):
            self.where = f'{name}:{n}'
            self.line(line)

    def put(self, *data):
        for b in data:
            if self.writing:
                self.image[self.pc] = b & 255
            self.pc += 1

    def word(self, v):
        self.put(v, v >> 8)

    def line(self, line):
        code, quote = '', False
        for c in line:                             # up to the comment
            quote ^= c == '"'
            if c == ';' and not quote:
                break
            code += c
        if not code.strip() or code[0] == '*':
            return
        label, rest = '', code
        if not code[0].isspace():
            label, _, rest = code.partition(' ') if ' ' in code else (code.split('\t')[0], '', '')
            label, colon, more = label.partition(':')
            rest = more + rest
        parts = rest.split(None, 1)
        op, args = (parts[0].lower() if parts else ''), (parts[1].strip() if len(parts) > 1 else '')
        if self.record is not None:
            if op == '.em':
                self.record = None
            else:
                self.record.append(line)
            return
        if op == '.do':
            self.depth.append(bool(all(self.depth) and self.number(args)))
            return
        if op == '.el':
            self.depth[-1] = not self.depth[-1] and all(self.depth[:-1])
            return
        if op == '.fi':
            self.depth.pop()
            return
        if not all(self.depth):
            return
        if op in ('.eq', '.se'):
            if label.lower() in self.defined:
                raise SyntaxError(f'{self.where}: {label} is a label already (names take no notice of case)')
            try:
                self.names[label.lower()] = self.value(args)
            except Unknown as e:
                if self.last:
                    raise SyntaxError(f'{self.where}: no {e}') from None
            return
        if op == '.ma':
            self.record = self.macros[(label or args.split()[0]).lower()] = []
            return
        if label:
            if label.lower() in self.defined:
                raise SyntaxError(f'{self.where}: {label} is defined twice (names take no notice of case)')
            self.defined.add(label.lower())
            self.names[label.lower()] = self.pc
        if not op:
            return
        if op[0] == '>':
            for l in list(self.macros[op[1:]]):
                self.line(l)
        elif op[0] == '.':
            self.directive(op, args)
        else:
            start = self.pc
            self.collecting = op in ('lxi', 'mvi', 'adi', 'aci', 'sui', 'sbi', 'ani', 'xri', 'ori', 'cpi')
            self.instruction(op, split(args) if args else [])
            self.collecting = False
            if self.writing:
                self.code[start] = self.pc - start
                self.lines[start] = self.where

    def directive(self, op, args):
        if op in ('.cr', '.sf', '.li'):
            return
        if op == '.tf':
            self.writing = bool(args)
        elif op == '.or':
            self.pc = self.number(args)
        elif op == '.in':
            where = self.where
            self.file(args)
            self.where = where
        elif op == '.bs':
            for _ in range(self.number(split(args)[0])):
                self.put(0)
        elif op in ('.db', '.dw'):
            self.collecting = True
            for a in split(args):
                if a.startswith('"'):
                    self.put(*a.strip('"').encode('latin1'))
                else:
                    v = self.number(a)
                    self.put(v) if op == '.db' else self.word(v)
            self.collecting = False
        elif op in ('.az', '.as'):
            text = args[1:args.rindex(args[0])].encode('latin1')
            self.put(*text, *([0] if op == '.az' else []))
        elif op == '.er':
            if self.last:
                raise SystemExit(f'{self.where}: {args}')
        else:
            raise SyntaxError(f'{self.where}: {op}')

    def instruction(self, op, args):
        low = [a.lower() for a in args]
        if op in PLAIN:
            self.put(PLAIN[op])
        elif op in WORD:
            self.put(WORD[op])
            self.word(self.number(args[0]))
        elif op in BYTE:
            self.put(BYTE[op], self.number(args[0]))
        elif op in SUMS:
            self.put(SUMS[op] + REG[low[0]])
        elif op in PAIRS:
            self.put(PAIRS[op] + 16 * PAIR[low[0]])
        elif op == 'mov':
            self.put(0x40 + 8 * REG[low[0]] + REG[low[1]])
        elif op == 'mvi':
            self.put(6 + 8 * REG[low[0]], self.number(args[1]))
        elif op in ('inr', 'dcr'):
            self.put((4 if op == 'inr' else 5) + 8 * REG[low[0]])
        elif op == 'lxi':
            self.put(1 + 16 * PAIR[low[0]])
            self.word(self.number(args[1]))
        elif op == 'rst':
            self.put(0xC7 + 8 * self.number(args[0]))
        else:
            raise SyntaxError(f'{self.where}: {op}')


if __name__ == '__main__':
    a = Assembler()
    start, program = a.assemble(sys.argv[1])
    Path(sys.argv[2]).write_bytes(program)
    Path(sys.argv[3]).write_text(json.dumps(a.names))
    print(f'{len(program)} bytes from ${start:04X}')
