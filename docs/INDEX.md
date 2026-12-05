# Which documents are whose

`docs/` holds three authors' documents side by side (architecture review C1, 2026-12-04). When in
doubt: ours describe the game we are making; the port's describe how expansion runs natively;
expansion's describe expansion itself. Ours are kept up to date by us; the others are changed only
where our work touches them.

## Ours (Pokémon Universe)

| Document | What it is |
|---|---|
| `STATUS.md` | Where we left off: one screen, read at the start of a session |
| `FIXES.md` | The one list of everything known to be broken, missing or untested |
| `REGION_TEMPLATE.md` | The checklist every region meets, and where each region stands |
| `UNIVERSE_DECISIONS.md` | Our decisions, with the alternatives and why (from 2026-12-02) |
| `GAME_CHANGES.md` | Every game change we made to expansion's files (file, what, why) |
| `MUSIC_PLACEHOLDERS.md` | Every stand-in song and what it stands in for |
| `JOURNAL.md` | The history of the work up to 2026-12-04 (later: the commits) |
| `reviews/` | Reviews of the project (the architecture review, 2026-12-04) |
| `plans/` | Plans for work not started yet (Emerald Legacy's features, 2026-12-04) |
| `INDEX.md` | This page |
| `../CLAUDE.md` | Instructions for Claude Code: the project, the rules (H1-H12), how to work |

## The native port's (uehlbran's pokeemerald-expansion-native)

| Document | What it is |
|---|---|
| `BUILDING.md` | How to build (PC, Windows, macOS; the handheld package and the "This project" notes are ours) |
| `RUNNING.md` | How to run, the options and settings |
| `ARCHITECTURE.md` | How the native port works |
| `UPGRADING.md` | How to move to a newer expansion |
| `UPSTREAM_MODIFICATIONS.md` | Every port fix to expansion's files (we add ours here too, under `PLATFORM_NATIVE`) |
| `DECISIONS.md` | The port's decisions, up to 2026-11-29 |
| `C-RULES.md` | The port's C rules |
| `RESEARCH.md`, `research/` | What the port's design is based on |

## Expansion's (rh-hideout/pokeemerald-expansion, its mdBook manual)

`README.md`, `upstream-README.md`, `CONTRIBUTING.md`, `upstream-CONTRIBUTING.md`, `CREDITS.md`,
`FEATURES.md`, `GETTING-STARTED.md`, `INSTALL.md`, `legacy_WSL1_INSTALL.md`, `STYLEGUIDE.md`,
`SUMMARY.md`, `book.toml`, `fix_links.py`, `mmbn_style_names.md`, `changelogs/`, `images/`,
`install/`, `local_mdbook/`, `team_procedures/`, `tutorials/`.
