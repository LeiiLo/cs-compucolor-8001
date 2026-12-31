// As much of a Compucolor 8001 as the game touches: an 8080 at 2 MHz, 32K of RAM from $8000 with the
// screen at the start of it, and the TMS 5501 (timers, keyboard port, sensor interrupt) at ports 0 to
// 15, where ISC's CPU board schematic puts it. There is no ROM.
(function (exports, Cpu) {
  const HZ = 2e6;
  const TICKS = 128;                                 // processor cycles to a step of a timer, 64 us
  const RST = [0xc7, 0xcf, 0xd7, 0xdf, 0xe7, 0xef, 0xf7, 0xff];
  const TIMERS = {9: 0, 10: 1, 11: 3, 12: 6, 13: 7};  // port to interrupt bit
  // The keyboard does not send ASCII but its own lines: bits 0-3 the key, 4 Control, 5 Shift, 6 the
  // code's 16 and 7 its 64 (manual, appendix A-2). This is what it sends for a key typed as this code.
  function keyboardByte(code) {
    const controls = {26: 90, 25: 89, 28: 92, 10: 74};     // the arrows are these with Control
    if (code in controls) return keyboardByte(controls[code]) | 0x10;
    if (code === 32) return 0x60;
    let shift = 0;
    if (code >= 97 && code <= 122) { code -= 32; shift = 0x20; }
    return code & 15 | (code & 16 ? 0x40 : 0) | (code & 64 ? 0x80 : 0) | shift;
  }

  class Machine {
    constructor(program, load = 0xa100) {
      this.mem = new Uint8Array(65536);
      this.mem.set(program, load);
      this.cpu = new Cpu(this.mem, this);
      this.cpu.pc = load;
      this.mask = 0; this.pending = 0; this.input = 0; this.output = 0; this.due = new Map();
      this.rings = 0;                                // how often the bell has begun to sound
      this.speed = 1;                                // a processor so many times faster than the 8001's, its timers unchanged
      this.left = false;                             // the program went back to the operating system
      this.lowestSp = 0x10000;
      this.watch = null;                             // address -> what to call when the processor gets there
      this.halt = false;                             // set by such a call to end run()
    }
    // A key goes down: its byte is on the port and the sensor line rises. There is no more to it.
    press(code) { this.input = keyboardByte(code); this.pending |= 1 << 2; }
    in(port) {
      // Output pin 7 picks which half of input lines 4 to 7 is read (the board's 74157). Low, it is the
      // other half, where the key's high bits are not.
      if (port === 1) return this.output & 0x80 ? this.input : this.input & 0x0f;
      const ready = this.pending & this.mask;
      if (port === 3) return ready ? 0x20 : 0;
      if (port === 2) {
        for (let i = 0; i < 8; i++) if (ready & 1 << i) { this.pending &= ~(1 << i); return RST[i]; }
        return 0xff;
      }
      throw new Error(`read of port ${port}`);
    }
    out(port, v) {
      if (port === 4) { if (v & 1) { this.mask = 0; this.pending = 0; this.due.clear(); } }
      else if (port === 7) {                           // the pins are the complement; pin 6 is the bell
        if (~v & 0x40 && !(this.output & 0x40)) this.rings++;
        this.output = ~v & 255;
      }
      else if (port === 8) this.mask = v;
      else if (port in TIMERS) { this.pending &= ~(1 << TIMERS[port]); this.due.set(TIMERS[port], this.cpu.cycles + v * TICKS * this.speed); }
      else throw new Error(`write of port ${port}`);
    }
    run(cycles) {
      const end = this.cpu.cycles + cycles, cpu = this.cpu;
      this.halt = false;
      while (cpu.cycles < end && !this.left && !this.halt) {
        cpu.step();
        if (cpu.pc < 0x8000) this.left = true;
        if (this.watch) this.watch.get(cpu.pc)?.();
        if (cpu.sp && cpu.sp < this.lowestSp) this.lowestSp = cpu.sp;
        for (const [bit, at] of this.due) if (cpu.cycles >= at) { this.pending |= 1 << bit; this.due.delete(bit); }
      }
    }
    // Run until the processor is about to do what is at an address, or for so many cycles.
    until(address, cycles = 10 * HZ) {
      const end = this.cpu.cycles + cycles;
      do this.run(1); while (this.cpu.pc !== address && this.cpu.cycles < end && !this.left);
      return this.cpu.pc === address;
    }
    // The 80 x 25 cells: the character, and its status.
    cell(column, row) {
      const at = 0x8000 + (row * 80 + column) * 2;
      return [this.mem[at], this.mem[at + 1]];
    }
  }
  exports.Machine = Machine;
  exports.HZ = HZ;
})(typeof module === 'undefined' ? (this.cc8001 = {}) : module.exports,
   typeof module === 'undefined' ? this.i8080.Cpu : require('./cpu8080.js').Cpu);
