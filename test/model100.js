// The Model 100 version's own program with as much of a Model 100 as it needs to be compared: no LCD
// (never busy), no keyboard (keys are put straight into the game), and the 4.096 ms interrupt that the
// ROM passes to the program's hook. Timing is the 8085's.
const {Cpu} = require('../emu/cpu8080.js');
const HZ = 2457600, TICK = 9830.4;

class Model100 {
  constructor(program, names) {
    this.mem = new Uint8Array(65536);
    this.mem.set(program, 0x8500);
    this.cpu = new Cpu(this.mem, this);
    this.cpu.rim = 3;                                   // only RST 7.5 comes through
    this.cpu.pc = 0x8500; this.cpu.sp = 0x8500;
    this.tick = TICK; this.left = false;
    const catches = names.catchkeys;                    // lda LastKeys / mov b,a / ret
    this.mem.set([0x3a, names.lastkeys & 255, names.lastkeys >> 8, 0x47, 0xc9], catches);
  }
  in(port) { return port === 0xe8 ? 0xff : 0; }
  out() {}
  run(cycles) {
    const cpu = this.cpu, end = cpu.cycles + cycles;
    do {
      cpu.step();
      if (cpu.pc < 0x8000 && cpu.pc !== 0x0040) this.left = true;
      if (cpu.cycles >= this.tick) { this.tick += TICK; this.waiting = true; }
      // one that comes while interrupts are off waits, until one instruction after EI
      if (this.waiting && cpu.ie && this.mem[cpu.pc - 1 & 0xffff] !== 0xfb && this.mem[0xf5ff] === 0xc3) {
        this.waiting = false; cpu.ie = false; cpu.push(cpu.pc); cpu.push(0x0040); cpu.pc = 0xf5ff;
      }
    } while (cpu.cycles < end && !this.left);
  }
  until(address, cycles = 10 * HZ) {
    const end = this.cpu.cycles + cycles;
    do this.run(1); while (this.cpu.pc !== address && this.cpu.cycles < end && !this.left);
    return this.cpu.pc === address;
  }
}
module.exports = {Model100, HZ};
