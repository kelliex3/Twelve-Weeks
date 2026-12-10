/**
 * @file Language registry - single source of truth for supported languages.
 */
'use strict';

const LANGUAGES = [
  { code: 'en', name: 'English', flag: 'gb', pluralRule: 'en', daemonByte: 0, hasTickerPool: true, rtl: false },
  { code: 'pl', name: 'Polski', flag: 'pl', pluralRule: 'pl', daemonByte: 1, hasTickerPool: true, rtl: false },
  { code: 'es', name: 'Español', flag: 'es', pluralRule: 'en', daemonByte: 2, hasTickerPool: false, rtl: false },
  { code: 'es-419', name: 'Español (Latinoamérica)', flag: 'mx', pluralRule: 'en', daemonByte: 18, hasTickerPool: false, rtl: false },
  { code: 'fr', name: 'Français', flag: 'fr', pluralRule: 'fr', daemonByte: 3, hasTickerPool: false, rtl: false },
  { code: 'it', name: 'Italiano', flag: 'it', pluralRule: 'en', daemonByte: 4, hasTickerPool: false, rtl: false },
  { code: 'de', name: 'Deutsch', flag: 'de', pluralRule: 'en', daemonByte: 5, hasTickerPool: false, rtl: false },
  { code: 'pt', name: 'Português', flag: 'pt', pluralRule: 'en', daemonByte: 7, hasTickerPool: false, rtl: false },
  { code: 'pt-BR', name: 'Português (Brasil)', flag: 'br', pluralRule: 'fr', daemonByte: 19, hasTickerPool: false, rtl: false },
  { code: 'nl', name: 'Nederlands', flag: 'nl', pluralRule: 'en', daemonByte: 8, hasTickerPool: false, rtl: false },
  { code: 'da', name: 'Dansk', flag: 'dk', pluralRule: 'en', daemonByte: 6, hasTickerPool: false, rtl: false },
  { code: 'no', name: 'Norsk', flag: 'no', pluralRule: 'en', daemonByte: 12, hasTickerPool: false, rtl: false },
  { code: 'sv', name: 'Svenska', flag: 'se', pluralRule: 'en', daemonByte: 13, hasTickerPool: false, rtl: false },
  { code: 'fi', name: 'Suomi', flag: 'fi', pluralRule: 'en', daemonByte: 11, hasTickerPool: false, rtl: false },
  { code: 'cs', name: 'Čeština', flag: 'cz', pluralRule: 'cs', daemonByte: 21, hasTickerPool: false, rtl: false },
  { code: 'hr', name: 'Hrvatski', flag: 'hr', pluralRule: 'ru', daemonByte: 23, hasTickerPool: false, rtl: false },
  { code: 'hu', name: 'Magyar', flag: 'hu', pluralRule: 'en', daemonByte: 24, hasTickerPool: false, rtl: false },
  { code: 'el', name: 'Ελληνικά', flag: 'gr', pluralRule: 'en', daemonByte: 20, hasTickerPool: false, rtl: false },
  { code: 'tr', name: 'Türkçe', flag: 'tr', pluralRule: 'en', daemonByte: 22, hasTickerPool: false, rtl: false },
  { code: 'ru', name: 'Русский', flag: 'ru', pluralRule: 'ru', daemonByte: 17, hasTickerPool: false, rtl: false },
  { code: 'ja', name: '日本語', flag: 'jp', pluralRule: 'none', daemonByte: 9, hasTickerPool: false, rtl: false },
  { code: 'ko', name: '한국어', flag: 'kr', pluralRule: 'none', daemonByte: 10, hasTickerPool: false, rtl: false },
  { code: 'zh-Hans', name: '简体中文', flag: 'cn', pluralRule: 'none', daemonByte: 15, hasTickerPool: false, rtl: false },
  { code: 'zh-Hant', name: '繁體中文', flag: 'tw', pluralRule: 'none', daemonByte: 14, hasTickerPool: false, rtl: false },
  { code: 'th', name: 'ไทย', flag: 'th', pluralRule: 'none', daemonByte: 16, hasTickerPool: false, rtl: false },
];

// the language byte sent to the daemon = index here (append only; kept in step with tools/loc/langs.py WIRE by tools/tests/test_lang_wire.py)
const WIRE = ['en', 'pl', 'es', 'fr', 'it', 'de', 'da', 'pt', 'nl', 'ja', 'ko', 'fi', 'no', 'sv', 'zh-Hant', 'zh-Hans', 'th', 'ru', 'es-419', 'pt-BR', 'el', 'cs', 'tr', 'hr', 'hu'];

const LANG_MAP = Object.fromEntries(LANGUAGES.map((l) => [l.code, l]));
const SUPPORTED_LANGS = LANGUAGES.map((l) => l.code);
const DAEMON_LANG_BYTES = Object.fromEntries(LANGUAGES.map((l) => [l.code, WIRE.indexOf(l.code)]));

function getLanguage(code) {
  return LANG_MAP[code] || LANG_MAP.en;
}

function isSupported(code) {
  return !!LANG_MAP[code];
}

// a system / saved language code -> a registered one: exact match, then the regional forms (pt-BR, es-MX -> es-419, zh-TW -> zh-Hant, nb -> no), then the base language
function normalizeLanguage(code) {
  const raw = String(code || '').replace('_', '-');
  const low = raw.toLowerCase();
  const exact = LANGUAGES.find((l) => l.code.toLowerCase() === low);
  if (exact) return exact.code;
  const [base, region = ''] = low.split('-');
  if (base === 'zh') return /^(hant|tw|hk|mo)$/.test(region) || low.includes('hant') ? 'zh-Hant' : 'zh-Hans';
  if (base === 'pt') return region === 'br' ? 'pt-BR' : 'pt';
  if (base === 'es') return region && region !== 'es' ? 'es-419' : 'es';
  if (base === 'nb' || base === 'nn') return 'no';
  return isSupported(base) ? base : 'en';
}

if (typeof module !== 'undefined' && module.exports) {
  module.exports = {
    LANGUAGES,
    WIRE,
    LANG_MAP,
    SUPPORTED_LANGS,
    DAEMON_LANG_BYTES,
    getLanguage,
    isSupported,
    normalizeLanguage,
  };
} else if (typeof window !== 'undefined') {
  window.I18N_LANGS = {
    LANGUAGES,
    WIRE,
    LANG_MAP,
    SUPPORTED_LANGS,
    DAEMON_LANG_BYTES,
    getLanguage,
    isSupported,
    normalizeLanguage,
  };
}
