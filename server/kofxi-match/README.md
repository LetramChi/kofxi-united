# kofxi-match: the code server

Where two players find each other by a six letter code, to play by internet without a VPN. It runs in Cloudflare Workers, in the free plan.
**The match does not go through it.** It gives to each one the addresses of the other, and the two games connect directly by UDP.

It knows nothing of the game: any port can use it as it is, and **the one that is running now too** (see "Another game").

- Running at `https://kofxi-match.kofxi.workers.dev`. To try it, open `/v1/ping` there: it has to say `ok=1`.
- The game's side of it is in [docs/netplay.md](../../docs/netplay.md), "By internet".

| File | What it is |
|---|---|
| `src/index.js` | all of the server: the door (`fetch`), the room (`MatchRoom`, one Durable Object for each code) and the list of the open ones (`OpenRooms`, one for all) |
| `wrangler.toml` | its name, and that it has Durable Objects with SQLite, the ones of the free plan |
| `package.json`, `package-lock.json` | Cloudflare's tool, `wrangler`, always the same version |
| `deploy.cmd` | puts it on internet. It is what is written below |

## Putting it on internet

Once, some ten minutes.

1. **An account** in https://dash.cloudflare.com/sign-up (free; Google's works). Confirm the mail, if they send one.
2. **Node.js**, the LTS version, from https://nodejs.org: the **Windows Installer (.msi)**. In "Tools for Native Modules" leave the box empty.
3. Open **`deploy.cmd`**. It does this, that can be written by hand in any system:

       npm ci                    the tools, in node_modules
       npx wrangler login        the browser opens: go in with the account, press Allow
       npx wrangler deploy       to internet

4. The first time of an account it asks for a **workers.dev subdomain**: `Y`, a short name, `Y`. It is of the whole account and is seen in the address, so better the project's than
   a person's. If it is taken, another one.
5. It ends with the address: `https://<name in wrangler.toml>.<subdomain>.workers.dev`. Open it with `/v1/ping` at the end: `ok=1`. A new subdomain may take some minutes.
6. That address goes in the game (`SERVER`, in `port/src/meet.c`).

**A change** in `src/index.js`: open `deploy.cmd` again. The address is the same. Pushing to GitHub does not change what is running, and deploying does not change the repository.

### What went wrong the first time

| What was seen | Why | What was done |
|---|---|---|
| Node.js was not found, with Node downloaded | the portable zip is not installed, and Windows does not know where it is | the .msi |
| npm fails for `node-gyp`, with the portable one | a piece was missing, most likely because the zip was not unpacked whole (paths too long for Windows) | the .msi; delete `node_modules` and open it again |
| the subdomain is asked for in the middle of the deploy | the account was new | step 4 |
| the address does not open just after | the subdomain is not everywhere yet | wait 5 minutes |
| "New major version of npm" | only a notice | nothing |
| `/v1/ping` well and every room 500, `error code: 1101` (30 December 2026) | a room with its hall open and a host who no longer asked set its alarm in the past: it sounded without end, and each time is a request, and the free plan's 100,000 of the day were spent (106,990 in Durable Objects > Usage, with some 2,000 of players; only 2,130 rows written) | `alarm()` never sets it in the past, and `touch()` writes less. What is spent comes back at 00:00 UTC |
| the new game asks for a route that is not there | the server on internet was the old one | `deploy.cmd` before giving out the new game |

### Other things that are useful

    npx wrangler whoami          which account
    npx wrangler tail            what it is asked for, as it comes
    npx wrangler rollback        back to the one before
    npx wrangler delete          out of internet
    npx wrangler dev             in this PC, with no account: http://127.0.0.1:8787

In https://dash.cloudflare.com, Workers & Pages, kofxi-match: how much it is used, its errors, and the subdomain. **Changing the subdomain changes the address**, and the games
that are out stop finding it.

No password nor key of Cloudflare is in the repository: `wrangler login` keeps its own in the user's folder. `node_modules/` and `.wrangler/` are not committed (`.gitignore`).

## What is said to it

A request is `application/x-www-form-urlencoded`; an answer, lines of `key=value`. There is no JSON to read in the game.

| | With | Answer |
|---|---|---|
| `GET /v1/ping` | | `ok proto seen` |
| `POST /v1/host` | `name ver lan pub v6 nat` | `code token ttl seen proto` |
| `GET /v1/poll` | `code token` | `state=waiting`, or `state=matched` and `name ver lan pub v6 nat seen` of who joins |
| `GET /v1/poll` with `gone=LAN\|PUB\|V6` | `code token` | who came, with those addresses, has left before the match: the room is open again for anybody. The answer is `state=waiting` |
| `POST /v1/join` | `code name ver lan pub v6 nat` | `state=ok` and the same of the host; or `error=` `not_found`, `version`, `busy` |
| `POST /v1/close` | `code token` | `ok=1` |
| `GET /v1/hall`, a WebSocket | the host: `code token ver`, and `tells=1` to be told who comes to play. Who watches: `code name ver` | what one sends goes to the others: the host's to the one he says (the first byte, 0 for all), the others' only to the host, with the number of who sends it. Text from the host: `X<number>` takes one out, `S0` `S1` spectators off and on, `P0` `P1` a match ends and begins. It closes with 4001 taken out, 4002 the room is over, 4003 it is not to be watched. Nothing is kept |
| `GET /v1/rooms` | `ver` | the open rooms of that version: `rooms=N`, `others=M` (that wait, of other versions of the same game) and `r0=code\|state\|set\|country\|wins-wins\|watch\|name`... at most 50. state: 0 waits, 1 there are two, 2 they play. No address |
| `GET /v1/poll` with `live=1` | `code token` | while they play: `state=live watchers=N` and `w0=id\|name\|lan\|pub\|v6`... |
| `POST /v1/watch` | as `join` | the host; or `error=` `not_found`, `not_started`, `version`, `busy` |

- `ver` (64 letters) has to be the same in both, letter by letter. `name` has 24 at most.
- `lan` (4 at most) and `pub` (2) are `address:port`, `v6` (2) is `[address]:port`, with commas. `nat` is only for people to read.
- `code`: six letters of `ABCDEFGHJKLMNPQRSTUVWXYZ23456789`. `token`: only the host has it, and without it nobody asks nor closes for him.
- The host has to ask at least once a minute, or the room goes away. Once they have met it is kept for 2 minutes, for another try from the same IP; anybody else gets `busy`.

## Another game

1. **The same server for all** is the easiest, and what is advised: nothing to deploy. `ver` has to begin with the game's name (`"KOF XI United 0.1.1"`, `"NGBC 0.1"`). With the code of
   another game the answer is `error=version`, and they never meet.
2. **One of its own**: copy this folder, another `name` in `wrangler.toml`, and `deploy.cmd`. In the same account it has the same subdomain: `https://ngbc-match.kofxi.workers.dev`. Nothing
   else is to be changed. The limits below are of the account: two servers do not have twice as much.

Then the game's side: what to take is in `docs/netplay.md`.

## How much it holds

The free plan, seen in Cloudflare's pages on 27 December 2026 ([Workers](https://developers.cloudflare.com/workers/platform/limits/),
[Durable Objects](https://developers.cloudflare.com/durable-objects/platform/pricing/)): 100,000 requests a day, and 100,000 rows written. They begin again at 00:00 UTC. If they end, no
code is given until then; the matches that are being played go on, for they do not go through here.

From 0.5.0 on the host opens the hall with `tells=1`, and the server tells him by that line (a piece of two bytes, `0 G`) when somebody comes to play: he asks `/v1/poll` at once, and otherwise only each 5 minutes, in case.
What the server sends by a WebSocket is not a request. A room that waits an hour is so some 12 questions and 6 alarms; 0.4.0 and older ask each second for 2 minutes and each 3 seconds after: some 1,280 an hour.
The game goes back to asking each 1 to 3 seconds if that line is lost, if nobody answers its "are you there?" (each 40 seconds, 15 to answer), or if the server is an older one, which does not send the first `0 G`.
The server knows by that same "are you there?" that the PC of a host has gone without a word: after 2 minutes without it the room is closed.

### The open rooms

A room is in the list only if its host asks for it, by his hall's line: `O1`, a tab, the set, a tab, `1` if there is somebody with him, a tab and his name. `O0` takes it out; `C3 2` is how the set goes. The answer is
`0 O 1`, or `0 O 2` if there is no place: 3 of the same house, 300 in all. The room tells the list only when something in it changes, and each 10 minutes that it is still there; one that says nothing for 30 goes out.
So an open room is some 6 to 10 requests more, and who looks at the list makes one each time (the game does not ask by itself, and not twice in 3 seconds). The country is what Cloudflare says of who creates the room.

**The first `deploy.cmd` with it** makes the second Durable Object by itself (`v2` in `wrangler.toml`). Games of before go on as they were: they do not know of the list. With a server of before, the new game
says THE LIST CANNOT BE SEEN NOW, and the rest works.

## Safety

- Anybody with the code gets the host's addresses: that is what it is for. **Two that play can see each other's IP**, as in any direct connection.
- A room is a few lines, erased when it closes or a while after the host stops asking.
- The game does not show any IP, and the packets between the two are closed with a key that depends on the code.
- **What one house can ask for in a minute** (`[[ratelimits]]` in `wrangler.toml`, `tooMany` in `index.js`; decided on 27 December 2026): 20 new rooms or codes tried, and 300 of the rest. Over it, the answer is
  429 `error=too_many`. A game that waits asks 60 times a minute at most, so four can wait in the same house. It counts by IPv4 address, or by the first half of an IPv6 one, and in each of Cloudflare's places apart.
- It stops who tries codes one after another, and makes the rooms' own quota last. **It does not stop everything**: a request that is refused is still one of the day's 100,000. Against somebody who sends that many there is
  only the paid plan, or a domain of one's own with Cloudflare's rules before the server.
- When a router uses another port for each address the two PCs may not connect directly, and no code server mends that: it needs a port opened in the router (UPnP, NAT-PMP) or a relay.
