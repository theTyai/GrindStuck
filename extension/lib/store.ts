import { browser } from 'wxt/browser';
import { emptyState, type Config, type State } from './types';

/** Kept on this computer only. Never synced to a Google or Mozilla account. */
const area = () => browser.storage.local;

async function read<T>(key: string): Promise<T | undefined> {
  return (await area().get(key))[key] as T | undefined;
}

export const loadConfig = () => read<Config>('config');
export const saveConfig = (config: Config) => area().set({ config });
export const loadState = async (): Promise<State> => ({ ...emptyState(), ...(await read<State>('state')) });
export const saveState = (state: State) => area().set({ state });
export const loadHolds = async () => (await read<Record<string, number>>('holds')) ?? {};
export const saveHolds = (holds: Record<string, number>) => area().set({ holds });

export type Message = { type: 'sync' } | { type: 'import' } | { type: 'configured' };
