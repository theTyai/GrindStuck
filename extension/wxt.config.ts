import { defineConfig } from 'wxt';

/**
 * Store builds: `npm run zip` makes the Chrome Web Store / Edge Add-ons zip,
 * `npm run zip:firefox` makes the AMO zip and the sources zip AMO asks for.
 * Every permission is explained in STORE_LISTING.md.
 */
export default defineConfig({
  outDir: 'build',
  manifest: ({ browser }) => ({
    name: 'GrindStuck Sync',
    short_name: 'GrindStuck',
    description: 'Keeps your latest accepted LeetCode solution to every problem in a GitHub repo of yours, and shows when one is missing.',
    // storage: settings and the sync queue. alarms: retry and the 30-minute check.
    // webRequest: notice a LeetCode submission finishing, to sync right away (read-only, nothing is changed or blocked).
    // declarativeNetRequestWithHostAccess: label the extension's own LeetCode requests as coming from leetcode.com.
    permissions: ['storage', 'alarms', 'webRequest', 'declarativeNetRequestWithHostAccess'],
    host_permissions: ['https://leetcode.com/*', 'https://api.github.com/*'],
    action: { default_title: 'GrindStuck Sync' },
    ...(browser === 'firefox' && {
      browser_specific_settings: {
        gecko: {
          // Must never change once the add-on is on AMO.
          id: 'grindstuck-sync@thetyai',
          strict_min_version: '140.0',
          data_collection_permissions: { required: ['websiteContent', 'authenticationInfo'] },
        },
        gecko_android: { strict_min_version: '142.0' },
      },
    }),
  }),
  zip: {
    artifactTemplate: '{{name}}-{{version}}-{{browser}}.zip',
    sourcesTemplate: '{{name}}-{{version}}-sources.zip',
    excludeSources: ['build/**', '.output/**', 'store/**', '*.zip'],
  },
});
