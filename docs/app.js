'use strict';

/*
 * K03 — Demo web statis.
 * Logika murni (validasi, M1, M2, S, ranking, pencarian) mencerminkan
 * implementasi C++17 di src/. Modul ini juga dapat di-require Node untuk
 * pengujian parity; UI hanya aktif bila `document` tersedia.
 */
const K03 = (function () {
  const JENIS_SCORES = Object.freeze({
    ORGANIK: 100,
    ANORGANIK_DAUR_ULANG: 75,
    RESIDU: 25,
    B3: 0
  });

  const KARAKTERISTIK_SCORES = Object.freeze({
    MUDAH_TERURAI: 100,
    DAPAT_DIDAUR_ULANG: 80,
    RESIDU: 30,
    BERBAHAYA: 0
  });

  const MISSING_TOKENS = new Set([
    '',
    'NA',
    'N/A',
    'NULL',
    'NIL',
    'TIDAK DIKETAHUI',
    'TIDAK_DIKETAHUI',
    'UNKNOWN'
  ]);

  const DATASET_CSV = `id,jenis_sampah,kontaminasi_persen,karakteristik_material,tingkat_bahaya,potensi_daur_ulang_persen,volume_kg_per_hari,data_origin,seed
K03-001,ANORGANIK_DAUR_ULANG,2.00,DAPAT_DIDAUR_ULANG,0,95.00,15.00,SYNTHETIC,42
K03-002,ORGANIK,0.00,MUDAH_TERURAI,0,100.00,5.00,SYNTHETIC,42
K03-003,RESIDU,100.00,RESIDU,2,0.00,500.00,SYNTHETIC,42
K03-004,B3,70.00,BERBAHAYA,4,0.00,1.00,SYNTHETIC,42
K03-005,ORGANIK,32.38,MUDAH_TERURAI,0,67.43,136.90,SYNTHETIC,42
K03-006,B3,46.16,BERBAHAYA,4,4.97,13.32,SYNTHETIC,42
K03-007,B3,51.99,BERBAHAYA,4,5.43,22.71,SYNTHETIC,42
K03-008,ANORGANIK_DAUR_ULANG,12.99,RESIDU,0,80.76,144.30,SYNTHETIC,42
K03-009,RESIDU,67.14,RESIDU,1,3.46,44.12,SYNTHETIC,42
K03-010,ORGANIK,26.50,MUDAH_TERURAI,1,59.10,107.52,SYNTHETIC,42
K03-011,ANORGANIK_DAUR_ULANG,9.26,DAPAT_DIDAUR_ULANG,1,93.36,92.62,SYNTHETIC,42
K03-012,ANORGANIK_DAUR_ULANG,13.37,DAPAT_DIDAUR_ULANG,1,91.60,68.54,SYNTHETIC,42
K03-013,RESIDU,63.29,RESIDU,1,0.55,63.93,SYNTHETIC,42
K03-014,ORGANIK,14.04,MUDAH_TERURAI,0,56.06,308.15,SYNTHETIC,42
K03-015,ORGANIK,24.81,MUDAH_TERURAI,1,52.70,222.74,SYNTHETIC,42
K03-016,RESIDU,45.00,RESIDU,2,15.37,40.72,SYNTHETIC,42
K03-017,ORGANIK,39.03,MUDAH_TERURAI,1,72.62,96.17,SYNTHETIC,42
K03-018,RESIDU,77.48,RESIDU,2,0.00,35.28,SYNTHETIC,42
K03-019,ORGANIK,31.21,MUDAH_TERURAI,1,72.03,133.00,SYNTHETIC,42
K03-020,RESIDU,60.49,RESIDU,2,19.55,51.01,SYNTHETIC,42
K03-021,ANORGANIK_DAUR_ULANG,15.56,RESIDU,0,88.75,84.47,SYNTHETIC,42
K03-022,ORGANIK,33.54,MUDAH_TERURAI,0,61.52,305.02,SYNTHETIC,42
K03-023,ANORGANIK_DAUR_ULANG,18.41,DAPAT_DIDAUR_ULANG,0,72.69,156.59,SYNTHETIC,42
K03-024,ANORGANIK_DAUR_ULANG,16.51,DAPAT_DIDAUR_ULANG,0,72.41,124.13,SYNTHETIC,42
K03-025,B3,45.16,BERBAHAYA,4,6.55,19.94,SYNTHETIC,42
K03-026,RESIDU,67.86,RESIDU,2,8.44,76.02,SYNTHETIC,42
K03-027,ORGANIK,20.48,RESIDU,0,50.69,37.65,SYNTHETIC,42
K03-028,B3,31.23,BERBAHAYA,3,7.17,33.76,SYNTHETIC,42
K03-029,RESIDU,51.47,RESIDU,1,0.00,41.59,SYNTHETIC,42
K03-030,ANORGANIK_DAUR_ULANG,6.90,DAPAT_DIDAUR_ULANG,1,88.68,68.33,SYNTHETIC,42
`;

  function trimValue(value) {
    if (value === undefined || value === null) {
      return '';
    }
    return String(value).trim();
  }

  function isMissingToken(value) {
    return MISSING_TOKENS.has(trimValue(value).toUpperCase());
  }

  function parseDoubleStrict(value) {
    const text = trimValue(value);
    if (text === '') {
      return null;
    }
    const parsed = Number(text);
    return Number.isFinite(parsed) ? parsed : null;
  }

  function parseIntStrict(value) {
    const text = trimValue(value);
    if (!/^[+-]?\d+$/.test(text)) {
      return null;
    }
    const parsed = Number.parseInt(text, 10);
    return Number.isSafeInteger(parsed) ? parsed : null;
  }

  function emptyCandidate() {
    return {
      id: '',
      jenisSampah: '',
      kontaminasiPersen: null,
      karakteristikMaterial: '',
      tingkatBahaya: null,
      potensiDaurUlangPersen: null,
      volumeKgPerHari: null,
      status: 'INVALID',
      statusReason: '',
      skorJenis: 0,
      skorKontaminasi: 0,
      skorKarakteristik: 0,
      m1: 0,
      m1Calculated: false,
      skorBahaya: 0,
      skorDaurUlang: 0,
      skorVolume: 0,
      m2: 0,
      m2Calculated: false,
      skorAkhir: 0,
      scored: false
    };
  }

  function validateRaw(raw) {
    const candidate = emptyCandidate();
    const invalidReasons = [];
    const missingReasons = [];
    let storable = true;

    const idText = trimValue(raw.id);
    if (isMissingToken(idText)) {
      missingReasons.push('id kosong');
      storable = false;
    } else {
      candidate.id = idText;
    }

    const jenisText = trimValue(raw.jenisSampah);
    if (isMissingToken(jenisText)) {
      missingReasons.push('jenis_sampah kosong');
    } else {
      candidate.jenisSampah = jenisText;
      if (!Object.prototype.hasOwnProperty.call(JENIS_SCORES, jenisText)) {
        invalidReasons.push('jenis_sampah tidak dikenal');
      }
    }

    const processDouble = (rawValue, fieldName, label, minimum, maximum) => {
      const text = trimValue(rawValue);
      if (isMissingToken(text)) {
        missingReasons.push(label + ' kosong');
        return;
      }
      const parsed = parseDoubleStrict(text);
      if (parsed === null) {
        invalidReasons.push(label + ' tidak dapat diparse');
        storable = false;
        return;
      }
      candidate[fieldName] = parsed;
      if (parsed < minimum || parsed > maximum) {
        invalidReasons.push(label + ' di luar rentang');
      }
    };

    processDouble(raw.kontaminasi, 'kontaminasiPersen', 'kontaminasi_persen', 0, 100);

    const karakteristikText = trimValue(raw.karakteristikMaterial);
    if (isMissingToken(karakteristikText)) {
      missingReasons.push('karakteristik_material kosong');
    } else {
      candidate.karakteristikMaterial = karakteristikText;
      if (!Object.prototype.hasOwnProperty.call(KARAKTERISTIK_SCORES, karakteristikText)) {
        invalidReasons.push('karakteristik_material tidak dikenal');
      }
    }

    const bahayaText = trimValue(raw.bahaya);
    if (isMissingToken(bahayaText)) {
      missingReasons.push('tingkat_bahaya kosong');
    } else {
      const parsed = parseIntStrict(bahayaText);
      if (parsed === null) {
        invalidReasons.push('tingkat_bahaya tidak dapat diparse');
        storable = false;
      } else {
        candidate.tingkatBahaya = parsed;
        if (parsed < 0 || parsed > 4) {
          invalidReasons.push('tingkat_bahaya di luar rentang');
        }
      }
    }

    processDouble(raw.potensiDaurUlang, 'potensiDaurUlangPersen', 'potensi_daur_ulang_persen', 0, 100);
    processDouble(raw.volume, 'volumeKgPerHari', 'volume_kg_per_hari', 1, 500);

    const allReasons = invalidReasons.concat(missingReasons);
    if (invalidReasons.length > 0) {
      candidate.status = 'INVALID';
    } else if (missingReasons.length > 0) {
      candidate.status = 'DATA_INCOMPLETE';
    } else {
      candidate.status = 'VALID';
    }
    candidate.statusReason = allReasons.join('; ');

    return { candidate, storable };
  }

  function parseCsvRows(text) {
    const rows = [];
    let row = [];
    let field = '';
    let inQuotes = false;

    for (let i = 0; i < text.length; i += 1) {
      const ch = text[i];
      if (inQuotes) {
        if (ch === '"') {
          if (text[i + 1] === '"') {
            field += '"';
            i += 1;
          } else {
            inQuotes = false;
          }
        } else {
          field += ch;
        }
      } else if (ch === '"') {
        inQuotes = true;
      } else if (ch === ',') {
        row.push(field);
        field = '';
      } else if (ch === '\n') {
        row.push(field);
        rows.push(row);
        row = [];
        field = '';
      } else if (ch !== '\r') {
        field += ch;
      }
    }
    if (inQuotes) {
      throw new Error('Tanda kutip CSV tidak ditutup');
    }
    if (field !== '' || row.length > 0) {
      row.push(field);
      rows.push(row);
    }
    return rows;
  }

  function parseDatasetCsv(text) {
    const rows = parseCsvRows(text);
    if (rows.length === 0) {
      throw new Error('CSV kosong');
    }
    const expectedHeader = [
      'id',
      'jenis_sampah',
      'kontaminasi_persen',
      'karakteristik_material',
      'tingkat_bahaya',
      'potensi_daur_ulang_persen',
      'volume_kg_per_hari',
      'data_origin',
      'seed'
    ];
    const header = rows[0].map(trimValue);
    if (header.length !== expectedHeader.length ||
        header.some((value, index) => value !== expectedHeader[index])) {
      throw new Error('Header CSV tidak sesuai');
    }

    const rawRecords = [];
    for (let i = 1; i < rows.length; i += 1) {
      if (rows[i].length === 1 && trimValue(rows[i][0]) === '') {
        continue;
      }
      if (rows[i].length !== expectedHeader.length) {
        throw new Error('Baris ' + (i + 1) + ': jumlah field ' + rows[i].length);
      }
      rawRecords.push({
        id: rows[i][0],
        jenisSampah: rows[i][1],
        kontaminasi: rows[i][2],
        karakteristikMaterial: rows[i][3],
        bahaya: rows[i][4],
        potensiDaurUlang: rows[i][5],
        volume: rows[i][6]
      });
    }
    return rawRecords;
  }

  function loadDefaultDataset() {
    const rawRecords = parseDatasetCsv(DATASET_CSV);
    const records = rawRecords.map((raw) => validateRaw(raw).candidate);
    if (records.length !== 30) {
      throw new Error('Dataset default harus tepat 30 record, ditemukan ' + records.length);
    }
    return records;
  }

  function normalizeCost(value, minimum, maximum) {
    if (maximum === minimum) {
      return 50;
    }
    return (100 * (maximum - value)) / (maximum - minimum);
  }

  function normalizeBenefit(value, minimum, maximum) {
    if (maximum === minimum) {
      return 50;
    }
    return (100 * (value - minimum)) / (maximum - minimum);
  }

  function canScoreM1(candidate) {
    return candidate.status === 'VALID' &&
      candidate.kontaminasiPersen !== null &&
      candidate.jenisSampah !== '' &&
      candidate.karakteristikMaterial !== '' &&
      Object.prototype.hasOwnProperty.call(JENIS_SCORES, candidate.jenisSampah) &&
      Object.prototype.hasOwnProperty.call(KARAKTERISTIK_SCORES, candidate.karakteristikMaterial);
  }

  function canScoreM2(candidate) {
    return candidate.status === 'VALID' &&
      candidate.tingkatBahaya !== null &&
      candidate.potensiDaurUlangPersen !== null &&
      candidate.volumeKgPerHari !== null &&
      candidate.tingkatBahaya >= 0 && candidate.tingkatBahaya <= 4 &&
      candidate.potensiDaurUlangPersen >= 0 && candidate.potensiDaurUlangPersen <= 100 &&
      candidate.volumeKgPerHari >= 1 && candidate.volumeKgPerHari <= 500;
  }

  function calculateM1(candidate, minimumKontaminasi, maximumKontaminasi) {
    if (!canScoreM1(candidate)) {
      return null;
    }
    const jenis = JENIS_SCORES[candidate.jenisSampah];
    const kontaminasi = normalizeCost(
      candidate.kontaminasiPersen,
      minimumKontaminasi,
      maximumKontaminasi
    );
    const karakteristik = KARAKTERISTIK_SCORES[candidate.karakteristikMaterial];
    return {
      jenis,
      kontaminasi,
      karakteristik,
      total: 0.5 * jenis + 0.3 * kontaminasi + 0.2 * karakteristik
    };
  }

  function calculateM2(candidate, minimumPotensi, maximumPotensi, minimumVolume, maximumVolume) {
    if (!canScoreM2(candidate)) {
      return null;
    }
    const bahaya = candidate.tingkatBahaya * 25;
    const daurUlang = normalizeBenefit(
      candidate.potensiDaurUlangPersen,
      minimumPotensi,
      maximumPotensi
    );
    const volume = normalizeBenefit(
      candidate.volumeKgPerHari,
      minimumVolume,
      maximumVolume
    );
    return {
      bahaya,
      daurUlang,
      volume,
      total: 0.4 * bahaya + 0.35 * daurUlang + 0.25 * volume
    };
  }

  function resetScores(records) {
    records.forEach((record) => {
      record.skorJenis = 0;
      record.skorKontaminasi = 0;
      record.skorKarakteristik = 0;
      record.m1 = 0;
      record.m1Calculated = false;
      record.skorBahaya = 0;
      record.skorDaurUlang = 0;
      record.skorVolume = 0;
      record.m2 = 0;
      record.m2Calculated = false;
      record.skorAkhir = 0;
      record.scored = false;
    });
  }

  function calculateAllScores(records) {
    resetScores(records);

    const summary = {
      validCount: 0,
      m1Calculated: 0,
      m2Calculated: 0,
      finalCalculated: 0,
      failedCount: 0,
      rangeM1: { available: false, minimum: 0, maximum: 0 },
      rangeM2: {
        available: false,
        minimumPotensi: 0,
        maximumPotensi: 0,
        minimumVolume: 0,
        maximumVolume: 0
      },
      firstError: ''
    };

    const validRecords = records.filter((record) => record.status === 'VALID');
    summary.validCount = validRecords.length;

    validRecords.forEach((record) => {
      if (!canScoreM1(record)) {
        return;
      }
      if (!summary.rangeM1.available) {
        summary.rangeM1.minimum = record.kontaminasiPersen;
        summary.rangeM1.maximum = record.kontaminasiPersen;
        summary.rangeM1.available = true;
      } else {
        summary.rangeM1.minimum = Math.min(summary.rangeM1.minimum, record.kontaminasiPersen);
        summary.rangeM1.maximum = Math.max(summary.rangeM1.maximum, record.kontaminasiPersen);
      }
    });

    validRecords.forEach((record) => {
      if (!canScoreM2(record)) {
        return;
      }
      if (!summary.rangeM2.available) {
        summary.rangeM2.minimumPotensi = record.potensiDaurUlangPersen;
        summary.rangeM2.maximumPotensi = record.potensiDaurUlangPersen;
        summary.rangeM2.minimumVolume = record.volumeKgPerHari;
        summary.rangeM2.maximumVolume = record.volumeKgPerHari;
        summary.rangeM2.available = true;
      } else {
        summary.rangeM2.minimumPotensi = Math.min(
          summary.rangeM2.minimumPotensi,
          record.potensiDaurUlangPersen
        );
        summary.rangeM2.maximumPotensi = Math.max(
          summary.rangeM2.maximumPotensi,
          record.potensiDaurUlangPersen
        );
        summary.rangeM2.minimumVolume = Math.min(
          summary.rangeM2.minimumVolume,
          record.volumeKgPerHari
        );
        summary.rangeM2.maximumVolume = Math.max(
          summary.rangeM2.maximumVolume,
          record.volumeKgPerHari
        );
      }
    });

    validRecords.forEach((record) => {
      const m1 = calculateM1(
        record,
        summary.rangeM1.minimum,
        summary.rangeM1.maximum
      );
      if (m1 === null) {
        record.status = 'DATA_INCOMPLETE';
        record.statusReason = 'M1: field M1 tidak lengkap';
        if (summary.firstError === '') {
          summary.firstError = record.id + ': M1 tidak dapat dihitung';
        }
        return;
      }
      record.skorJenis = m1.jenis;
      record.skorKontaminasi = m1.kontaminasi;
      record.skorKarakteristik = m1.karakteristik;
      record.m1 = m1.total;
      record.m1Calculated = true;
      summary.m1Calculated += 1;
    });

    validRecords.forEach((record) => {
      if (record.status !== 'VALID') {
        return;
      }
      const m2 = calculateM2(
        record,
        summary.rangeM2.minimumPotensi,
        summary.rangeM2.maximumPotensi,
        summary.rangeM2.minimumVolume,
        summary.rangeM2.maximumVolume
      );
      if (m2 === null) {
        record.status = 'DATA_INCOMPLETE';
        record.statusReason = 'M2: field M2 tidak lengkap';
        if (summary.firstError === '') {
          summary.firstError = record.id + ': M2 tidak dapat dihitung';
        }
        return;
      }
      record.skorBahaya = m2.bahaya;
      record.skorDaurUlang = m2.daurUlang;
      record.skorVolume = m2.volume;
      record.m2 = m2.total;
      record.m2Calculated = true;
      summary.m2Calculated += 1;
    });

    records.forEach((record) => {
      if (record.status !== 'VALID') {
        return;
      }
      if (record.m1Calculated && record.m2Calculated) {
        record.skorAkhir = 0.5 * record.m1 + 0.5 * record.m2;
        record.scored = true;
        summary.finalCalculated += 1;
      } else {
        record.status = 'DATA_INCOMPLETE';
        if (record.statusReason === '') {
          record.statusReason = 'S: komponen M1/M2 belum lengkap';
        }
      }
    });

    summary.failedCount = summary.validCount - summary.finalCalculated;
    return summary;
  }

  function comparePriority(a, b) {
    if (a.skorAkhir !== b.skorAkhir) {
      return b.skorAkhir - a.skorAkhir;
    }
    if (a.m1 !== b.m1) {
      return b.m1 - a.m1;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  }

  function selectionSortByPriority(records) {
    const sorted = records.slice();
    let comparisons = 0;
    let swaps = 0;
    for (let i = 0; i < sorted.length; i += 1) {
      let best = i;
      for (let j = i + 1; j < sorted.length; j += 1) {
        comparisons += 1;
        if (comparePriority(sorted[j], sorted[best]) < 0) {
          best = j;
        }
      }
      if (best !== i) {
        const temporary = sorted[i];
        sorted[i] = sorted[best];
        sorted[best] = temporary;
        swaps += 1;
      }
    }
    return { sorted, comparisons, swaps };
  }

  function buildRanking(records) {
    const eligible = records.filter(
      (record) => record.status === 'VALID' && record.scored
    );
    const excluded = records
      .filter((record) => !(record.status === 'VALID' && record.scored))
      .map((record) => ({
        id: record.id,
        status: record.status,
        reason: record.statusReason ||
          (record.status === 'VALID' ? 'S belum dihitung' : 'status bukan VALID')
      }));
    const result = selectionSortByPriority(eligible);
    return {
      ranking: result.sorted,
      excluded,
      comparisons: result.comparisons,
      swaps: result.swaps
    };
  }

  function searchById(records, id) {
    const target = trimValue(id);
    for (let i = 0; i < records.length; i += 1) {
      if (records[i].id === target) {
        return records[i];
      }
    }
    return null;
  }

  function searchByJenis(records, jenis) {
    const target = trimValue(jenis);
    for (let i = 0; i < records.length; i += 1) {
      if (records[i].jenisSampah === target) {
        return records[i];
      }
    }
    return null;
  }

  function addRecord(records, raw) {
    const validation = validateRaw(raw);
    if (!validation.storable) {
      return {
        ok: false,
        message: 'Ditolak: ' + validation.candidate.statusReason
      };
    }
    if (searchById(records, validation.candidate.id) !== null) {
      return { ok: false, message: 'Gagal menambah: ID duplikat ' + validation.candidate.id };
    }
    records.push(validation.candidate);
    return { ok: true, record: validation.candidate };
  }

  function removeById(records, id) {
    const target = trimValue(id);
    for (let i = 0; i < records.length; i += 1) {
      if (records[i].id === target) {
        records.splice(i, 1);
        return true;
      }
    }
    return false;
  }

  function formatScore(value, available) {
    return available ? Number(value).toFixed(2) : 'NA';
  }

  function initUi() {
    const state = {
      records: [],
      summary: null,
      ranking: null,
      excluded: []
    };

    const byId = (id) => document.getElementById(id);

    function escapeHtml(value) {
      return String(value)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;')
        .replace(/"/g, '&quot;')
        .replace(/'/g, '&#39;');
    }

    function badge(status) {
      const className = status === 'VALID'
        ? 'valid'
        : status === 'DATA_INCOMPLETE'
          ? 'incomplete'
          : 'invalid';
      return '<span class="badge ' + className + '">' + escapeHtml(status) + '</span>';
    }

    function invalidateScores() {
      resetScores(state.records);
      state.summary = null;
      state.ranking = null;
      state.excluded = [];
    }

    function renderDatasetInfo() {
      const validCount = state.records.filter((record) => record.status === 'VALID').length;
      byId('datasetInfo').textContent =
        state.records.length + ' record di memori; VALID=' + validCount +
        '; data sintetis seed 42. Ranking hanya memakai record VALID terskor.';
    }

    function renderTable() {
      const tbody = byId('dataTable').querySelector('tbody');
      const rows = state.records.map((record, index) => {
        const cells = [
          '<td class="num">' + (index + 1) + '</td>',
          '<td>' + escapeHtml(record.id) + '</td>',
          '<td>' + escapeHtml(record.jenisSampah || 'NA') + '</td>',
          '<td class="num">' + (record.kontaminasiPersen === null ? 'NA' : record.kontaminasiPersen.toFixed(2)) + '</td>',
          '<td>' + escapeHtml(record.karakteristikMaterial || 'NA') + '</td>',
          '<td class="num">' + (record.tingkatBahaya === null ? 'NA' : record.tingkatBahaya) + '</td>',
          '<td class="num">' + (record.potensiDaurUlangPersen === null ? 'NA' : record.potensiDaurUlangPersen.toFixed(2)) + '</td>',
          '<td class="num">' + (record.volumeKgPerHari === null ? 'NA' : record.volumeKgPerHari.toFixed(2)) + '</td>',
          '<td>' + badge(record.status) + '</td>',
          '<td class="num">' + formatScore(record.m1, record.m1Calculated) + '</td>',
          '<td class="num">' + formatScore(record.m2, record.m2Calculated) + '</td>',
          '<td class="num"><strong>' + formatScore(record.skorAkhir, record.scored) + '</strong></td>',
          '<td class="reason">' + escapeHtml(record.statusReason || '') + '</td>',
          '<td><button class="danger" data-delete="' + escapeHtml(record.id) + '">Hapus</button></td>'
        ];
        return '<tr>' + cells.join('') + '</tr>';
      });
      tbody.innerHTML = rows.join('');
      renderDatasetInfo();
    }

    function renderRanking() {
      const summary = byId('rankingSummary');
      const tbody = byId('rankTable').querySelector('tbody');
      const excludedBox = byId('excluded');

      if (state.ranking === null) {
        summary.textContent = 'Belum dihitung. Tekan "Hitung M1/M2/S + Ranking".';
        tbody.innerHTML = '';
        excludedBox.textContent = 'Belum dihitung.';
        return;
      }

      const summaryInfo = state.summary;
      const rangeText = summaryInfo.rangeM1.available
        ? 'Rentang kontaminasi VALID: ' + summaryInfo.rangeM1.minimum.toFixed(2) +
          '–' + summaryInfo.rangeM1.maximum.toFixed(2) + '%; '
        : '';
      summary.textContent =
        'S = 0.50*M1 + 0.50*M2. Final dihitung ' + summaryInfo.finalCalculated +
        '/' + summaryInfo.validCount + ' record VALID. ' + rangeText +
        'Selection Sort manual: ' + state.ranking.comparisons + ' perbandingan, ' +
        state.ranking.swaps + ' pertukaran.';

      tbody.innerHTML = state.ranking.ranking.map((record, index) => (
        '<tr>' +
          '<td class="num">' + (index + 1) + '</td>' +
          '<td>' + escapeHtml(record.id) + '</td>' +
          '<td>' + escapeHtml(record.jenisSampah) + '</td>' +
          '<td class="num">' + record.m1.toFixed(2) + '</td>' +
          '<td class="num">' + record.m2.toFixed(2) + '</td>' +
          '<td class="num"><strong>' + record.skorAkhir.toFixed(2) + '</strong></td>' +
          '<td>' + badge(record.status) + '</td>' +
        '</tr>'
      )).join('');

      if (state.excluded.length === 0) {
        excludedBox.textContent = 'Tidak ada record yang dikecualikan.';
      } else {
        excludedBox.innerHTML = '<strong>' + state.excluded.length +
          ' record tidak masuk ranking:</strong><ul class="excluded-list">' +
          state.excluded.map((item) => (
            '<li>' + escapeHtml(item.id) + ' — ' + badge(item.status) + ' — ' +
            escapeHtml(item.reason) + '</li>'
          )).join('') + '</ul>';
      }
    }

    function renderAll() {
      renderTable();
      renderRanking();
    }

    function describeRecord(record) {
      const rows = [
        ['ID', escapeHtml(record.id)],
        ['Status', badge(record.status)],
        ['Jenis', escapeHtml(record.jenisSampah || 'NA')],
        ['Kontaminasi', record.kontaminasiPersen === null ? 'NA' : record.kontaminasiPersen.toFixed(2) + '%'],
        ['Karakteristik', escapeHtml(record.karakteristikMaterial || 'NA')],
        ['Bahaya', record.tingkatBahaya === null ? 'NA' : String(record.tingkatBahaya)],
        ['Potensi daur ulang', record.potensiDaurUlangPersen === null ? 'NA' : record.potensiDaurUlangPersen.toFixed(2) + '%'],
        ['Volume', record.volumeKgPerHari === null ? 'NA' : record.volumeKgPerHari.toFixed(2) + ' kg/hari'],
        ['M1', formatScore(record.m1, record.m1Calculated)],
        ['M2', formatScore(record.m2, record.m2Calculated)],
        ['S', formatScore(record.skorAkhir, record.scored)],
        ['Alasan', escapeHtml(record.statusReason || '-')]
      ];
      return '<div class="detail">' + rows.map(([label, value]) => (
        '<div><span>' + label + '</span>' + value + '</div>'
      )).join('') + '</div>';
    }

    function showSearchResult(html) {
      byId('searchResult').innerHTML = html;
    }

    function resetDataset() {
      state.records = loadDefaultDataset();
      state.summary = null;
      state.ranking = null;
      state.excluded = [];
      renderAll();
      showSearchResult('Dataset default 30 record dimuat. Data fiktif, seed 42.');
      byId('formMsg').textContent = '';
    }

    byId('btnLoad').addEventListener('click', resetDataset);
    byId('btnReset').addEventListener('click', resetDataset);

    byId('btnScore').addEventListener('click', () => {
      state.summary = calculateAllScores(state.records);
      state.ranking = buildRanking(state.records);
      state.excluded = state.ranking.excluded;
      renderAll();
    });

    byId('btnSearchId').addEventListener('click', () => {
      const query = byId('searchId').value;
      const record = searchById(state.records, query);
      if (record === null) {
        showSearchResult('ID tidak ditemukan: ' + escapeHtml(query));
        return;
      }
      showSearchResult('<strong>Linear Search ID menemukan:</strong>' + describeRecord(record));
    });

    byId('btnSearchJenis').addEventListener('click', () => {
      const query = byId('searchJenis').value;
      const record = searchByJenis(state.records, query);
      if (record === null) {
        showSearchResult('Jenis tidak ditemukan: ' + escapeHtml(query || '(kosong)'));
        return;
      }
      showSearchResult('<strong>Linear Search jenis menemukan record pertama:</strong>' + describeRecord(record));
    });

    byId('formAdd').addEventListener('submit', (event) => {
      event.preventDefault();
      const form = event.target;
      const raw = {
        id: form.elements.id.value,
        jenisSampah: form.elements.jenis_sampah.value,
        kontaminasi: form.elements.kontaminasi_persen.value,
        karakteristikMaterial: form.elements.karakteristik_material.value,
        bahaya: form.elements.tingkat_bahaya.value,
        potensiDaurUlang: form.elements.potensi_daur_ulang_persen.value,
        volume: form.elements.volume_kg_per_hari.value
      };
      const result = addRecord(state.records, raw);
      const box = byId('formMsg');
      if (!result.ok) {
        box.textContent = result.message;
        return;
      }
      invalidateScores();
      renderAll();
      box.innerHTML = 'Record <strong>' + escapeHtml(result.record.id) +
        '</strong> ditambahkan dengan status ' + badge(result.record.status) +
        (result.record.statusReason
          ? ' — ' + escapeHtml(result.record.statusReason)
          : '') +
        '. Tekan "Hitung M1/M2/S + Ranking" untuk memperbarui skor.';
    });

    byId('dataTable').addEventListener('click', (event) => {
      const button = event.target.closest('button[data-delete]');
      if (button === null) {
        return;
      }
      const id = button.getAttribute('data-delete');
      if (!window.confirm('Hapus record ' + id + '?')) {
        return;
      }
      if (removeById(state.records, id)) {
        invalidateScores();
        renderAll();
        showSearchResult('Record dihapus: ' + escapeHtml(id) +
          '. Tekan "Hitung M1/M2/S + Ranking" untuk memperbarui skor.');
      }
    });

    resetDataset();
  }

  const api = {
    DATASET_CSV,
    JENIS_SCORES,
    KARAKTERISTIK_SCORES,
    trimValue,
    isMissingToken,
    validateRaw,
    parseDatasetCsv,
    loadDefaultDataset,
    normalizeCost,
    normalizeBenefit,
    calculateM1,
    calculateM2,
    calculateAllScores,
    selectionSortByPriority,
    buildRanking,
    searchById,
    searchByJenis,
    addRecord,
    removeById,
    formatScore
  };

  if (typeof module !== 'undefined' && module.exports) {
    module.exports = api;
  }
  if (typeof window !== 'undefined' && typeof document !== 'undefined') {
    window.K03 = api;
    if (document.readyState === 'loading') {
      document.addEventListener('DOMContentLoaded', initUi);
    } else {
      initUi();
    }
  }

  return api;
})();
