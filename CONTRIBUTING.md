# Contributing to TurnAP

TurnAP is early, and help is welcome.

- **Ideas, questions, feedback:** open an issue.
- **Code or docs:** fork the repo, make your change on a branch, and open a pull request describing what you changed and how you tested it.
- **Hardware changes:** follow the test order in [docs/safety.md](docs/safety.md): no rope attached, then low speed, then full speed. Say in your pull request which of those you ran.

One rule is not up for debate: nothing outside the ESP32 may delay or override a stop.
