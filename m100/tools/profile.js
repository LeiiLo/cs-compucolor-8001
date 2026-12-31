'use strict';
// Where the time goes: cycles by phase of a frame and by routine. const p = profile(m); ...; p.stop(); console.log(p.report()).
const PHASES = ['ScanKeys', 'UpdatePlayer', 'Shoot', 'UpdateThings', 'UpdateShots', 'UpdateCamera', 'PaintMap', 'DrawThings', 'DrawShots', 'DrawPlayer', 'SendChanged',
    'UpdatePanel', 'WaitFrame'];

module.exports = function profile(m, hooks = {}) {
    const {symbols, start} = m, end = start + m.image.length;
    const code = Object.entries(symbols).filter(([, at]) => at >= start && at < end).sort((a, b) => a[1] - b[1]);
    const owner = new Array(end - start);
    let next = 0, label = '?';
    for (let at = start; at < end; at++) {
        while (next < code.length && code[next][1] <= at) label = code[next++][0];
        owner[at - start] = label;
    }
    const starts = new Map(PHASES.concat(Object.keys(hooks)).filter(name => name in symbols || name.toUpperCase() in symbols).map(name => [m.address(name), name]));
    const spent = {}, phases = {}, calls = {};
    let last = m.cycles, routine = '?', phase = '?', frames = 0, shown = 0;
    m.onRange(start, end - start, offset => {
        const at = offset + 0x8000, now = m.cycles, took = now - last;
        last = now;
        const key = phase + '/' + routine;
        spent[key] = (spent[key] ?? 0) + took;
        phases[phase] = (phases[phase] ?? 0) + took;
        routine = owner[at - start];
        const name = starts.get(at);
        if (name) {
            if (PHASES.includes(name)) phase = name;
            calls[name] = (calls[name] ?? 0) + 1;
            if (name === 'ScanKeys') frames++;
            if (name === 'SendChanged') shown++;
            hooks[name]?.();
        }
    });
    return {spent, phases, calls, report(top = 40) {
        const share = n => (n / frames / 1572.864).toFixed(1).padStart(6) + '%';
        const lines = [`${frames} frames, ${(100 * shown / frames).toFixed(0)}% shown. Shares of a frame:`];
        for (const [name, n] of Object.entries(phases).sort((a, b) => b[1] - a[1])) lines.push(`${share(n)} ${name}, ${(calls[name] / frames).toFixed(2)} times`);
        lines.push('', ...Object.entries(spent).sort((a, b) => b[1] - a[1]).slice(0, top).map(([key, n]) => `${share(n)} ${key}`));
        return lines.join('\n');
    }};
};
