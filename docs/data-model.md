# Backend data model

The backend holds the Gemini API key, proxies every AI call, and stores workout history. Prototype on Cloud Run with Firestore, then harden.

| Table | Key fields | Purpose |
|---|---|---|
| `users` | id, created_at, device_id | One row per person |
| `sessions` | id, user_id, started_at, duration_sec, avg_speed_jpm, max_speed_jpm, total_jumps, hit_count | One row per workout; main input to adaptive programs |
| `hits` | id, session_id, offset_sec, current_spike_ma | Each stop event; tunes thresholds across users |
| `form_feedback` | id, session_id, offset_sec, cue_text, category | Every coaching cue, tagged by posture, foot placement, rhythm, or good form |
| `generated_programs` | id, user_id, created_at, source_session_ids, workout_json | What Gemini generated and from which input |

## Rules

- Keep raw session data separate from AI output.
- Log the exact prompt and response of every Gemini call.
- The app never calls Gemini directly or ships an API key.
