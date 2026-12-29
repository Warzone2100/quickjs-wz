/*
 * Checks that math has the exact same results on every platform (see detmath/README.md)
 *
 * NOTE: If this fails, WZ builds may desync with each other. Don't just update the expected hashes.
 */

const NUM_INPUTS = 20000;

/* Hash of the exact bits of the added numbers */
let hash;
const bits = new DataView(new ArrayBuffer(8));
function addNumber(v) {
    bits.setFloat64(0, v);
    if (v !== v) {
        bits.setBigUint64(0, 1n); /* the bits of a NaN may differ */
    }
    for (let i = 0; i < 8; ++i) {
        hash = Math.imul(hash ^ bits.getUint8(i), 16777619);
    }
}

/* xorshift32, returns [0, 1) */
let randomState = 1234;
function random() {
    randomState ^= randomState << 13;
    randomState ^= randomState >>> 17;
    randomState ^= randomState << 5;
    return (randomState >>> 0) / 4294967296;
}

const inputs = [0, -0, 0.5, -0.5, 1, -1, 2, -2, 3, 10, Infinity, -Infinity, NaN, 1e-310, 1e300, Math.PI, -Math.PI / 2];
while (inputs.length < NUM_INPUTS) {
    switch (inputs.length % 6) {
        case 0: inputs.push(random()); break;
        case 1: inputs.push(random() * 2 - 1); break;
        case 2: inputs.push(random() * 1024 - 512); break;
        case 3: inputs.push(Math.floor(random() * 2001 - 1000) / 4); break;
        case 4: inputs.push(random() * 1048576); break;
        default: inputs.push(random() * 1e12); break;
    }
}

const checks = [
    ["Math.acos()", Math.acos, 0x95294AD6],
    ["Math.acosh()", Math.acosh, 0x433F2AAB],
    ["Math.asin()", Math.asin, 0xE2296E3F],
    ["Math.asinh()", Math.asinh, 0x9DF5C822],
    ["Math.atan()", Math.atan, 0x6050FC5E],
    ["Math.atan2()", Math.atan2, 0xF4ACD8C6],
    ["Math.atanh()", Math.atanh, 0x37C2F553],
    ["Math.cbrt()", Math.cbrt, 0xBB16CD57],
    ["Math.cos()", Math.cos, 0x04E9AC90],
    ["Math.cosh()", Math.cosh, 0xF168D408],
    ["Math.exp()", Math.exp, 0x96FAC6D2],
    ["Math.expm1()", Math.expm1, 0x13740482],
    ["Math.hypot()", Math.hypot, 0x49E2055C],
    ["Math.log()", Math.log, 0xF32FE491],
    ["Math.log10()", Math.log10, 0xA7C9AEB9],
    ["Math.log1p()", Math.log1p, 0x7C86FFB7],
    ["Math.log2()", Math.log2, 0x461E577F],
    ["Math.pow()", Math.pow, 0x58ADDA92],
    ["Math.sin()", Math.sin, 0x17DB1115],
    ["Math.sinh()", Math.sinh, 0x4FF46450],
    ["Math.sqrt()", Math.sqrt, 0x106BF2B0],
    ["Math.tan()", Math.tan, 0x7E23172B],
    ["Math.tanh()", Math.tanh, 0x9EAC08BD],
    ["the ** operator", (x, y) => x ** y, 0x58ADDA92],
    ["+, -, *, / and %", (x, y) => (x * y) / (x - 0.1) + (y / 3) % 0.7, 0xD6FEB3F4],
];

let failed = 0;
for (const [name, func, expected] of checks) {
    hash = 0x811C9DC5 | 0;
    for (let i = 0; i < inputs.length; ++i) {
        addNumber(func(inputs[i], inputs[(i * 7 + 3) % inputs.length]));
    }
    const actual = hash >>> 0;
    if (actual !== expected) {
        ++failed;
        print(`${name}: got 0x${actual.toString(16).toUpperCase().padStart(8, "0")}, expected 0x${expected.toString(16).toUpperCase().padStart(8, "0")}`);
    }
}
if (failed > 0) {
    throw new Error(`${failed} math check(s) failed`);
}
