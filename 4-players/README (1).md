# Players Module

Add, edit and delete players in the league system.
**Owner:** member 4

## Files

| File        | Purpose                                   |
|-------------|-------------------------------------------|
| `players.h` | Public functions of the module            |
| `players.c` | Implementation                            |

## Dependencies

- `../1-common-league/common.h` (member 1): the `Player`, `Team` and `Position` types, the global lists `players` and `teams`, the limits (`MAX_NAME`, `MAX_SQUAD`, `MAX_PLAYERS`), and `generateId()`.

## Functions

```c
Player *addPlayer(const char *name, int number, Position position, int teamId);
bool    updatePlayer(int playerId, const char *name, int number,
                     Position position, int teamId);
bool    deletePlayer(int playerId);
bool    isNumberTaken(int teamId, int number);
```

| Function         | Returns                                         | Description                                           |
|------------------|-------------------------------------------------|-------------------------------------------------------|
| `addPlayer`      | Pointer to the new player, or `NULL` on error   | Adds a player with a new id and zeroed statistics     |
| `updatePlayer`   | `true` on success, `false` on error             | Changes name, number, position and team               |
| `deletePlayer`   | `true` on success, `false` if id not found      | Removes the player from the list                      |
| `isNumberTaken`  | `true` if the number is used in that team       | Checks a shirt number inside one team                 |

## Validation rules

`addPlayer` and `updatePlayer` fail (and change nothing) when:

- the name is `NULL` or empty
- the shirt number is not between 1 and 99
- the position is not one of `GK`, `DF`, `MF`, `FW`
- the team id does not exist
- the shirt number is already used by another player in the same team
- the team already has `MAX_SQUAD` (25) players
- (add only) the player list is full (`MAX_PLAYERS`)
- (update only) the player id does not exist

Names longer than `MAX_NAME - 1` characters are cut to fit.

## Behavior notes

- **Ids:** a new player gets `generateId(L_PLAYERS)`.
- **New players** start with `goals`, `assists` and `minutes` equal to 0.
- **Update:** a player can keep his own shirt number. The number is only checked when it or the team changes.
- **Delete:** the rest of the list is shifted down, so the order is kept and `generateId` (last id + 1) never repeats an id.
- **Pointer from `addPlayer`:** it points inside the global array. Do not keep it after a delete, because the entries move.

## Example

```c
Player *p = addPlayer("Mohamed Salah", 10, FW, 1);
if (p == NULL) {
    /* invalid input, number taken, squad full... */
}

updatePlayer(p->id, "Mohamed Salah", 11, FW, 1);   /* change number */

if (isNumberTaken(1, 7)) { /* number 7 is used in team 1 */ }

deletePlayer(p->id);
```

## Known limitation

`deletePlayer` does not check `playerRecords` inside the matches. If a deleted player appears in a played match, that record will point to an id that no longer exists. The team should decide: block the delete in that case, or ignore such records when displaying.
