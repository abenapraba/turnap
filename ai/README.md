# AI layer

Every AI call goes through the backend proxy. None of it is in the safety loop: the AI may advise and coach, but it can never delay or override a stop.

| File | Used for |
|---|---|
| [prompts/form-coaching.md](prompts/form-coaching.md) | One form cue from a short video clip |
| [prompts/adaptive-programming.md](prompts/adaptive-programming.md) | Tomorrow's interval workout from recent sessions |
| [schemas/form-cue.schema.json](schemas/form-cue.schema.json) | Response shape for form coaching |
| [schemas/workout.schema.json](schemas/workout.schema.json) | Response shape for adaptive programming |
