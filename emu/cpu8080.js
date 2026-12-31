// An Intel 8080. The opcodes it does not document stop it: 0x20 and 0x30 are the 8085's RIM and SIM,
// which must not be left in a program moved here from the Model 100.
(function (exports) {
  const PARITY = new Uint8Array(256);
  for (let i = 0; i < 256; i++) {
    let n = 0;
    for (let b = 0; b < 8; b++) n += i >> b & 1;
    PARITY[i] = n & 1 ? 0 : 4;
  }
  // Flags as PUSH PSW has them: S Z 0 AC 0 P 1 CY.
  const S = 0x80, Z = 0x40, AC = 0x10, CY = 0x01;
  const SZP = new Uint8Array(256);
  for (let i = 0; i < 256; i++) SZP[i] = (i & S) | (i ? 0 : Z) | PARITY[i] | 2;

  // How many states more, or fewer, the 8085 takes: for comparing with the Model 100.
  function STATES85(op, t) {
    if (op >= 0x40 && op < 0x80) return t === 5 ? -1 : op === 0x76 ? -2 : 0;              // MOV r,r; HLT
    if (op < 0x40) return (op & 7) === 3 ? 1 : ((op & 7) === 4 || (op & 7) === 5) && t === 5 ? -1 : 0;
    if ((op & 7) === 0) return t === 11 ? 1 : (op & 0xc7) === 0xc0 ? 1 : 0;               // Rcc 12 or 6
    if ((op & 7) === 4) return t === 17 ? 1 : -2;                                         // Ccc 18 or 9
    if ((op & 7) === 5 || (op & 7) === 7) return t === 4 ? 0 : 1;                         // PUSH, CALL, RST
    if (op === 0xe3) return -2;                                                            // XTHL
    if (op === 0xe9 || op === 0xf9) return 1;
    return 0;
  }
  class Cpu {
    constructor(mem, io) {
      this.mem = mem; this.io = io;
      this.r = new Uint8Array(8);                    // B C D E H L - A
      this.f = 2; this.pc = 0; this.sp = 0; this.cycles = 0; this.ie = false; this.halted = false;
    }
    fetch() { const v = this.mem[this.pc]; this.pc = this.pc + 1 & 0xffff; return v; }
    word() { const lo = this.fetch(); return lo | this.fetch() << 8; }
    rw(a) { return this.mem[a] | this.mem[a + 1 & 0xffff] << 8; }
    ww(a, v) { this.mem[a] = v & 255; this.mem[a + 1 & 0xffff] = v >> 8; }
    push(v) { this.sp = this.sp - 2 & 0xffff; this.ww(this.sp, v); }
    pop() { const v = this.rw(this.sp); this.sp = this.sp + 2 & 0xffff; return v; }
    get hl() { return this.r[4] << 8 | this.r[5]; }
    set hl(v) { this.r[4] = v >> 8; this.r[5] = v; }
    pair(p) { return p === 3 ? this.sp : this.r[p * 2] << 8 | this.r[p * 2 + 1]; }
    setPair(p, v) { if (p === 3) this.sp = v & 0xffff; else { this.r[p * 2] = v >> 8; this.r[p * 2 + 1] = v; } }
    get(i) { return i === 6 ? this.mem[this.hl] : this.r[i]; }
    set(i, v) { if (i === 6) this.mem[this.hl] = v & 255; else this.r[i] = v; }
    cond(c) {
      const f = this.f;
      return [!(f & Z), !!(f & Z), !(f & CY), !!(f & CY), !(f & 4), !!(f & 4), !(f & S), !!(f & S)][c];
    }
    add(v, carry) {
      const a = this.r[7], t = a + v + carry;
      this.f = SZP[t & 255] | (t > 255 ? CY : 0) | ((a & 15) + (v & 15) + carry > 15 ? AC : 0);
      this.r[7] = t;
    }
    sub(v, borrow) {
      const a = this.r[7], t = a - v - borrow;
      this.f = SZP[t & 255] | (t < 0 ? CY : 0) | ((a & 15) - (v & 15) - borrow >= 0 ? AC : 0);
      return t & 255;
    }
    alu(op, v) {
      const r = this.r;
      switch (op) {
        case 0: this.add(v, 0); break;
        case 1: this.add(v, this.f & CY); break;
        case 2: r[7] = this.sub(v, 0); break;
        case 3: r[7] = this.sub(v, this.f & CY); break;
        case 4: { const ac = (r[7] | v) & 8 ? AC : 0; r[7] &= v; this.f = SZP[r[7]] | ac; break; }
        case 5: r[7] ^= v; this.f = SZP[r[7]]; break;
        case 6: r[7] |= v; this.f = SZP[r[7]]; break;
        case 7: this.sub(v, 0); break;
      }
    }
    step() {
      const at = this.pc, op = this.fetch(), r = this.r;
      let t = 4;
      if (op === 0x76) { this.halted = true; t = 7; }
      else if (op >= 0x40 && op < 0x80) { const d = op >> 3 & 7, s = op & 7; this.set(d, this.get(s)); t = d === 6 || s === 6 ? 7 : 5; }
      else if (op >= 0x80 && op < 0xc0) { this.alu(op >> 3 & 7, this.get(op & 7)); t = (op & 7) === 6 ? 7 : 4; }
      else if (op < 0x40) {
        const p = op >> 4 & 3, d = op >> 3 & 7;
        switch (op & 7) {
          case 0:                        // RIM and SIM only where an 8085 is asked for, to run the original
            if (op === 0x20 && this.rim !== undefined) r[7] = this.rim;
            else if (op && !(op === 0x30 && this.rim !== undefined)) this.bad(op, at);
            break;
          case 1:
            if (op & 8) { const v = this.hl + this.pair(p); this.f = this.f & ~CY | (v > 0xffff ? CY : 0); this.hl = v & 0xffff; }
            else this.setPair(p, this.word());
            t = 10; break;
          case 2:
            t = 7;
            if (op === 0x02 || op === 0x12) this.mem[this.pair(p)] = r[7];
            else if (op === 0x0a || op === 0x1a) r[7] = this.mem[this.pair(p)];
            else if (op === 0x22) { this.ww(this.word(), this.hl); t = 16; }
            else if (op === 0x2a) { this.hl = this.rw(this.word()); t = 16; }
            else if (op === 0x32) { this.mem[this.word()] = r[7]; t = 13; }
            else { r[7] = this.mem[this.word()]; t = 13; }
            break;
          case 3: this.setPair(p, this.pair(p) + (op & 8 ? -1 : 1) & 0xffff); t = 5; break;
          case 4: case 5: {
            const down = op & 1, v = this.get(d) + (down ? -1 : 1) & 255;
            this.set(d, v);
            this.f = SZP[v] | this.f & CY | ((down ? (v & 15) !== 15 : (v & 15) === 0) ? AC : 0);
            t = d === 6 ? 10 : 5; break;
          }
          case 6: this.set(d, this.fetch()); t = d === 6 ? 10 : 7; break;
          case 7: {
            const a = r[7], c = this.f & CY;
            if (d === 0) { r[7] = a << 1 | a >> 7; this.f = this.f & ~CY | a >> 7; }
            else if (d === 1) { r[7] = a >> 1 | a << 7; this.f = this.f & ~CY | a & 1; }
            else if (d === 2) { r[7] = a << 1 | c; this.f = this.f & ~CY | a >> 7; }
            else if (d === 3) { r[7] = a >> 1 | c << 7; this.f = this.f & ~CY | a & 1; }
            else if (d === 4) {
              let add = 0, carry = c;
              if ((this.f & AC) || (a & 15) > 9) add = 6;
              if (c || (a >> 4) > 9 || ((a >> 4) >= 9 && (a & 15) > 9)) { add |= 0x60; carry = 1; }
              this.add(add, 0); this.f = this.f & ~CY | carry;
            }
            else if (d === 5) r[7] = ~a;
            else if (d === 6) this.f |= CY;
            else this.f ^= CY;
            break;
          }
        }
      } else {
        const p = op >> 4 & 3, c = op >> 3 & 7;
        switch (op & 7) {
          case 0: t = 5; if (this.cond(c)) { this.pc = this.pop(); t = 11; } break;
          case 1:
            t = 10;
            if (!(op & 8)) { const v = this.pop(); if (p === 3) { r[7] = v >> 8; this.f = v & 0xd5 | 2; } else this.setPair(p, v); }
            else if (op === 0xc9) this.pc = this.pop();
            else if (op === 0xe9) { this.pc = this.hl; t = 5; }
            else if (op === 0xf9) { this.sp = this.hl; t = 5; }
            else this.bad(op, at);
            break;
          case 2: { const a = this.word(); t = 10; if (this.cond(c)) this.pc = a; else if (this.rim !== undefined) t = 7; break; }
          case 3:
            if (op === 0xc3) { this.pc = this.word(); t = 10; }
            else if (op === 0xd3) { this.io.out(this.fetch(), r[7]); t = 10; }
            else if (op === 0xdb) { r[7] = this.io.in(this.fetch()); t = 10; }
            else if (op === 0xe3) { const v = this.rw(this.sp); this.ww(this.sp, this.hl); this.hl = v; t = 18; }
            else if (op === 0xeb) { const v = this.hl; this.hl = this.pair(1); this.setPair(1, v); t = 4; }
            else if (op === 0xf3) this.ie = false;
            else if (op === 0xfb) this.ie = true;
            else this.bad(op, at);
            break;
          case 4: { const a = this.word(); t = 11; if (this.cond(c)) { this.push(this.pc); this.pc = a; t = 17; } break; }
          case 5:
            if (!(op & 8)) { this.push(p === 3 ? r[7] << 8 | this.f : this.pair(p)); t = 11; }
            else if (op === 0xcd) { const a = this.word(); this.push(this.pc); this.pc = a; t = 17; }
            else this.bad(op, at);
            break;
          case 6: this.alu(c, this.fetch()); t = 7; break;
          case 7: this.push(this.pc); this.pc = c * 8; t = 11; break;
        }
      }
      if (this.rim !== undefined) t += STATES85(op, t);
      this.cycles += t;
    }
    bad(op, at) { throw new Error(`no 8080 opcode ${op.toString(16)} at ${at.toString(16)}`); }
  }
  exports.Cpu = Cpu;
})(typeof module === 'undefined' ? (this.i8080 = {}) : module.exports);
