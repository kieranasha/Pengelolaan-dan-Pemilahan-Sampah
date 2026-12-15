'use strict';

const fs = require('fs');
const path = require('path');

const root = path.join(__dirname, '..');
const html = fs.readFileSync(path.join(root, 'web', 'index.html'), 'utf8');
const script = fs.readFileSync(path.join(root, 'web', 'app.js'), 'utf8');

const referencedIds = [...script.matchAll(/byId\('([^']+)'\)/g)]
  .map((match) => match[1]);
const uniqueIds = [...new Set(referencedIds)];
const missingIds = uniqueIds.filter(
  (id) => !new RegExp('id="' + id + '"').test(html)
);

const externalAssets = [...html.matchAll(/(?:src|href)="(https?:[^"]+)"/g)]
  .map((match) => match[1]);

const requiredFiles = ['style.css', 'app.js'];
const missingFiles = requiredFiles.filter(
  (file) => !html.includes(file) || !fs.existsSync(path.join(root, 'web', file))
);

console.log('DOM ids referenced: ' + uniqueIds.length);
console.log('DOM ids missing: ' + missingIds.length +
  (missingIds.length > 0 ? ' -> ' + missingIds.join(', ') : ''));
console.log('Required local assets missing: ' + missingFiles.length +
  (missingFiles.length > 0 ? ' -> ' + missingFiles.join(', ') : ''));
console.log('External assets: ' + externalAssets.length +
  (externalAssets.length > 0 ? ' -> ' + externalAssets.join(', ') : ''));

if (missingIds.length > 0 || missingFiles.length > 0 || externalAssets.length > 0) {
  process.exitCode = 1;
}
