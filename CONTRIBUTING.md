# Contributing to SuperRun

## Before starting

1. Read `README.md`, the GDD and the development plan.
2. Check the GitHub Project board and select an Issue assigned to your module.
3. Confirm that the task does not require an unapproved change to a shared interface.
4. Pull the latest `main` before creating a branch.

## Branch naming

Use short-lived task branches:

- `feat/<issue-number>-short-description`
- `fix/<issue-number>-short-description`
- `docs/<issue-number>-short-description`

Examples: `feat/12-player-jump`, `fix/31-stomp-collision`, `docs/8-update-readme`.

## Commits

Make small commits with clear messages. Examples:

- `feat(player): add grounded jump`
- `fix(collision): detect stomp from above`
- `docs(readme): add Linux build steps`

## Pull requests

Every Pull Request should:

- Link the related Issue using `Closes #<number>` when appropriate.
- State what changed and why.
- List the files changed.
- Explain how the change was built and tested.
- Mention any interface changes or dependencies.
- Include screenshots/video for visible UI or gameplay changes when useful.

Ask at least one teammate to review. The author is responsible for understanding the code and responding to review comments.

## Shared interfaces

Do not independently rename shared classes, methods, event types, coordinate units or data fields. Discuss the change with the affected module owners first, update the architecture documentation, and then implement the coordinated change.

## Build rule

The project must build after each merge to `main`. If a task is not yet fully implemented, keep the incomplete code behind a safe stub or do not merge it into the stable branch.
