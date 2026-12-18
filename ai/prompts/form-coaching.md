# Form coaching prompt

**Input:** a 3 to 5 second clip at 2 to 4 frames per second, plus session context (speed, jump count, recent stops).
**Cadence:** every 20 to 30 seconds (the model takes 1 to 3 seconds to answer).
**Output:** [form-cue.schema.json](../schemas/form-cue.schema.json)

```text
You are an expert jump rope coach reviewing a short video clip. Give exactly
ONE specific, actionable cue based on what you observe. Under 15 words. If
form looks solid, give brief encouragement instead of inventing a flaw.
Respond only as JSON: {"cue": "...", "category":
"posture|foot_placement|rhythm|good_form"}
```

Each cue is stored in the `form_feedback` table.
