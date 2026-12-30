# US party display names

Use `--party-name` on the desktop command line to show up to six letters for
one or more of the four playable characters. For example, this starts
EarthBound with George and Claire as the first two party members' display names.

```sh
build/cpp/eb_cpp --assets /path/to/earthbound.ebpak \
    --party-name 1:George --party-name 2:Claire
```

The numbers identify the characters, even when the party changes order.

| Number | Character |
| --- | --- |
| 1 | Ness |
| 2 | Paula |
| 3 | Jeff |
| 4 | Poo |

Each name takes one to six ASCII letters, uppercase or lowercase. Omit the
option for any character whose saved name you want to see. The same options
work with `--native-session 1 --save /path/to/game.srm` to continue an
existing game in the native engine. Mother 2 rejects this option.

## What changes

The display names apply for the current launch. Include them in a shortcut
to reuse them on later launches. The game still asks for a name when starting
a new file. The original US naming keyboard and save slots keep their five-letter
limit. The next byte in a character record holds the level, so storing a sixth
letter there would damage the character. Starting without these options brings
back the saved names.

The display code uses separate names for party dialogue, prepared battle
messages, character selection, menu titles, HP/PP meters, coffee and tea text,
and the Cast sequence.
Six-letter meter labels use a narrower advance to fit the same four tiles
and keep the status symbol clear.

The file selection screen still uses the saved name. A restored snapshot
can show old lettering until the game redraws a window.

## Checking the feature

With tests enabled, run `game_session_tests`, `native_party_state_tests` and
`native_party_name_input_tests` for character records, text and prepared
messages. For a check using local imported assets, run the following command.

```sh
build/cpp/party_name_display_reference /path/to/earthbound.ebpak /path/to/mother2.ebpak
```

The reference uses synthetic saves and controller input in both sessions. It
compares George with Georgy in the Status screen title and HP/PP meter,
checks that the sixth letter stays inside each label, verifies the game slots
and their backups, and checks rejection of the option in Mother 2.
The `native_coffee_text_reference` and `native_cast_text_reference` tests take
the same pack paths to check the special lettering routines.
