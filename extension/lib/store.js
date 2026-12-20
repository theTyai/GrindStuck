import { browser } from 'wxt/browser';
import { emptyState } from './state';

/** Kept on this computer only. Never synced to a Google or Mozilla account. */
const area = () => browser.storage.local;

async function read(key) {
  return (await area().get(key))[key];
}

/** { repo: 'owner/name', token, timeZone, importSince, username }. Only solves at or after importSince (unix seconds, 0 for all) are pushed. */
export const loadConfig = () => read('config');
export const saveConfig = (config) => area().set({ config });
export const loadState = async () => ({ ...emptyState(), ...(await read('state')) });
export const saveState = (state) => area().set({ state });
export const loadHolds = async () => (await read('holds')) ?? {};
export const saveHolds = (holds) => area().set({ holds });

