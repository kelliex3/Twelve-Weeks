// Post kit: a ready caption per platform from the template, the hook and the clip credit. The team edits and posts by hand.

const BASE = ['#TLOU2', '#TheLastOfUsPart2', '#TLOU', '#Factions', '#TwelveWeeks'];
const LINK = 'twelve-weeks.com';

const LEAD = {
  clip: ['Clip of the day', 'Today\'s clip', 'Clip of the day from the community'],
  montage: ['Montage', 'Best of the week', 'Community montage'],
  notes: ['Update is live', 'Patch notes', 'New update'],
};

function lead(st) {
  const k = LEAD[st.template] || LEAD.clip;
  return k[new Date().getDate() % k.length];
}

const cap = (s) => (s ? s.charAt(0).toUpperCase() + s.slice(1).toLowerCase() : '');

export function captions(st) {
  const hook = st.template === 'notes' ? (st.notesTitle || '') : (st.hook || '');
  const h = hook ? cap(hook.replace(/\s+/g, ' ').trim()) : '';
  const by = st.credit ? st.credit.replace(/^clip\s*(by|:)?\s*/i, '').trim() : '';
  const credit = by ? `🎥 ${by}` : '';
  const line = st.template === 'notes'
    ? 'Full patch notes on the site.'
    : 'Free multiplayer mod for The Last of Us Part II on PC.';
  const join = (parts) => parts.filter(Boolean).join('\n');
  return {
    x: join([h || lead(st), credit, '', `${line} ${LINK}`, '#TLOU2 #TwelveWeeks']),
    tiktok: join([h ? `${h} 🔥` : lead(st), credit, '', line, [...BASE, '#gaming', '#pcgaming', '#fyp'].join(' ')]),
    instagram: join([h || lead(st), credit, '', `${line} Link in bio.`, '', [...BASE, '#gaming', '#pcgaming', '#thelastofus', '#tlou2factions', '#ps5', '#gamingclips'].join(' ')]),
    youtube: join([`${h || lead(st)} #shorts`, credit, '', `${line} ${LINK}`, BASE.slice(0, 3).join(' ')]),
  };
}

export const PLATFORMS = [['x', 'X'], ['tiktok', 'TikTok'], ['instagram', 'Instagram'], ['youtube', 'YouTube Shorts']];
