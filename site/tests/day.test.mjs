import assert from 'node:assert/strict';
import { test } from 'node:test';
import { dayIn, resetTime } from '../src/day.js';

test('a solve before the reset counts for the previous LeetCode day', () => {
  assert.equal(dayIn('2026-12-19T03:00:00+05:45'), '2026-12-18');
  assert.equal(dayIn('2026-12-19T05:44:59+05:45'), '2026-12-18');
  assert.equal(dayIn('2026-12-19T05:29:59+05:30'), '2026-12-18');
});

test('a solve from the reset on counts for the new day', () => {
  assert.equal(dayIn('2026-12-19T05:45:00+05:45'), '2026-12-19');
  assert.equal(dayIn('2026-12-19T05:30:00+05:30'), '2026-12-19');
  assert.equal(dayIn('2026-12-19T06:00:00+05:45'), '2026-12-19');
});

test('another time zone can still be chosen', () => {
  assert.equal(dayIn('2026-12-18T21:15:00Z', 'Asia/Kathmandu'), '2026-12-19');
});

test('the reset is shown in local time', () => {
  const now = new Date('2026-12-19T05:28:00Z');
  assert.equal(resetTime(now, 'Asia/Kathmandu'), '5:45 AM');
  assert.equal(resetTime(now, 'Asia/Kolkata'), '5:30 AM');
});
