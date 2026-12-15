'use strict';

const K03 = require('../web/app.js');

function number(value) {
  return Number(value).toFixed(2);
}

function scoreOrNa(available, value) {
  return available ? number(value) : 'NA';
}

function printVector(label, candidate) {
  process.stdout.write([
    label,
    candidate.id,
    candidate.status,
    scoreOrNa(candidate.m1Calculated, candidate.m1),
    scoreOrNa(candidate.m2Calculated, candidate.m2),
    scoreOrNa(candidate.scored, candidate.skorAkhir)
  ].join('|') + '\n');
}

function makeCandidate(id, jenis, kontaminasi, karakteristik, bahaya, potensi, volume) {
  return K03.validateRaw({
    id,
    jenisSampah: jenis,
    kontaminasi,
    karakteristikMaterial: karakteristik,
    bahaya,
    potensiDaurUlang: potensi,
    volume
  }).candidate;
}

const dataset = K03.loadDefaultDataset();
K03.calculateAllScores(dataset);

const ids = ['K03-001', 'K03-002', 'K03-003', 'K03-004'];
ids.forEach((id, index) => {
  printVector('P0' + (index + 1), K03.searchById(dataset, id));
});

const sameRange = makeCandidate(
  'P-005', 'ORGANIK', '20', 'MUDAH_TERURAI', '2', '50', '10'
);
K03.calculateAllScores([sameRange]);
printVector('P05', sameRange);

const invalidBahaya = makeCandidate(
  'P-006', 'ORGANIK', '20', 'MUDAH_TERURAI', '5', '50', '10'
);
K03.calculateAllScores([invalidBahaya]);
printVector('P06', invalidBahaya);

const incompleteKontaminasi = makeCandidate(
  'P-007', 'ORGANIK', '', 'MUDAH_TERURAI', '2', '50', '10'
);
K03.calculateAllScores([incompleteKontaminasi]);
printVector('P07', incompleteKontaminasi);

const unknownJenis = makeCandidate(
  'P-008', 'SAMPAH_CAMPUR', '20', 'MUDAH_TERURAI', '2', '50', '10'
);
K03.calculateAllScores([unknownJenis]);
printVector('P08', unknownJenis);

const duplicate = K03.addRecord(dataset, {
  id: 'K03-001',
  jenisSampah: 'ORGANIK',
  kontaminasi: '20',
  karakteristikMaterial: 'MUDAH_TERURAI',
  bahaya: '2',
  potensiDaurUlang: '50',
  volume: '10'
});
process.stdout.write('P09|DUPLICATE|' + (duplicate.ok ? 'ACCEPTED' : 'REJECTED') + '\n');

const firstOrganik = K03.searchByJenis(dataset, 'ORGANIK');
process.stdout.write('P10|SEARCH_ORGANIK|' +
  (firstOrganik === null ? 'NOT_FOUND' : firstOrganik.id) + '\n');

const rankedDataset = K03.loadDefaultDataset();
K03.calculateAllScores(rankedDataset);
const ranking = K03.buildRanking(rankedDataset).ranking;
process.stdout.write('P11|RANKING|' + ranking[0].id + '|' +
  ranking[ranking.length - 1].id + '\n');
