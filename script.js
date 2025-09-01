const fs = require('fs');

// Read JSON input from file or stdin (for testing, I will read from file input.json)
const inputJSON = fs.readFileSync('input.json', 'utf8');
const data = JSON.parse(inputJSON);

const n = data.keys.n;
const k = data.keys.k;

function baseToDecimal(value, base) {
    return parseInt(value, parseInt(base));
}

// Extract roots and convert to decimal
let roots = [];

for (let key in data) {
    if (key === "keys") continue;
    const root = data[key];
    const base = root.base;
    const value = root.value;
    const decimalValue = baseToDecimal(value, base);
    roots.push(decimalValue);
}

// Use first k roots
roots = roots.slice(0, k);

// Function to multiply two polynomials
function multiplyPoly(p1, p2) {
    let result = new Array(p1.length + p2.length - 1).fill(0);

    for (let i = 0; i < p1.length; i++) {
        for (let j = 0; j < p2.length; j++) {
            result[i + j] += p1[i] * p2[j];
        }
    }

    return result;
}

// Build polynomial from roots (x - r1)(x - r2)... = 0
// Start with polynomial 1 (constant)
let poly = [1]; // represents polynomial "1"

// For each root r, multiply poly by (x - r) = [1, -r]
for (const r of roots) {
    poly = multiplyPoly(poly, [1, -r]);
}

// Output polynomial coefficients
// Poly is an array of coefficients starting from highest degree to constant term
// Actually poly[0] corresponds to x^degree, poly[degree] to constant

// For clarity, print coefficients in descending power order
console.log('Polynomial coefficients (highest degree to constant):');
console.log(poly);
