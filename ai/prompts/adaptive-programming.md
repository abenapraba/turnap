# Adaptive programming prompt

**Input:** the last 7 to 14 sessions as JSON (from the `sessions` table).
**When:** at the end of a session.
**Output:** [workout.schema.json](../schemas/workout.schema.json), stored in `generated_programs` with the source session ids.

```text
You are a jump rope program generator. Using the recent session history,
output tomorrow's interval workout. Increase difficulty by no more than 10%
week over week unless hit rate is very low. If hit rate is high, hold or
reduce difficulty.
```
