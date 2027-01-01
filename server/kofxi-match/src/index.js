// kofxi-match: where two players find each other by a code, to play by internet without a VPN.
//
// The match does not go through here. It only gives to each one the addresses the other has in his network and from
// internet (STUN); then both games connect directly by UDP. It knows nothing of the game: README.md.
//
// A request is application/x-www-form-urlencoded; an answer, lines of "key=value". No JSON is needed in the game.
//
//   GET  /v1/ping                                -> ok=1, seen=<public IP, as HTTP sees it>
//   POST /v1/host   name ver lan pub v6 nat      -> code token ttl seen
//   GET  /v1/poll?code=&token=                   -> state=waiting | state=matched + who joins
//   POST /v1/join   code name ver lan pub v6 nat -> state=ok + the host | error=...
//   POST /v1/close  code token                   -> ok=1
//   POST /v1/watch  code name ver lan pub v6 nat -> state=ok + the host | error=...
//
// To watch: in the match the host goes on asking /v1/poll, with live=1. The room is then "live", /v1/watch writes down each
// one who wants to see it, and the host's next poll has the list (watchers=N, w0=id|name|lan|pub|v6 ...).
//
// The hall, for those who watch (a WebSocket): GET /v1/hall?code=&token=&ver= the host's, GET /v1/hall?code=&name=&ver= who watches.
// What the host sends goes to one of them (its first byte, his number) or to all (0); what they send, to the host, with their number in front.
// Text is for the server itself, only from the host: X<number> he is taken out, S0 S1 nobody more may watch, or they may, P1 P0 they play, or not.
// It ends with 4001: taken out; 4002: the room is over; 4003: nobody may watch. While the host's is open the room is alive.
//
// With tells=1 the host is told by that line when somebody comes to play (0 G), and so he asks /v1/poll only now and then: each time he asks is one of
// the plan's requests, and what goes out by a WebSocket is not. He gets one G as the line opens: that is how the game knows that this server tells.
//
// The line (line=1 in the hall, of 0.6.1 on): a room where several take turns. The host is one more: he may play, wait or watch. All are in by the hall, and it is the room that
// knows whose turn it is. key= is a number that each game makes up: with it, who has lost his line comes back to his place. What goes as bytes has in front who sends it (0: the server),
// and what comes, whom it is for. To all, each time that something changes:
//   0 L  "set rule plays pair me wins1 wins2 host open code" and a line for each one, "id role is name", with tabs. rule: W the winner stays, H the host does. role: 0 he watches, 1 2 he plays, 3... his
//        place in the line. is: as the game says it (not ready, trains, ready, checks his buttons). pair: whose turn it is now has a number, and a code that only the two get.
//   id t text   what somebody says, out of the fights. In them it goes to 1P, and he tells the others, as in the other halls: the fight itself goes that way too.
//   0 Z  the room is over.
// From them, as text: R<is>; Q1 Q0 into the line, out of it; N his turn is for the next one; A<pair>\n<form> how to reach him, that the other of the pair gets (0 A); Z<pair> <0|1> the two do not hear
// each other (1: they did); F he wants the fight from its beginning (1P gets 0 C id); B he leaves. From 1P: P1 P0 C. Only from the host: E<set>, U<rule>, X<id>, O.
// The host is who made the room, until he goes: then, the one who has been in it for longer. It is over when there is nobody.
//
// The open rooms: the host says by that line O1<tab>set<tab>1 if there are two<tab>name, and his room is in the list (O0: it is not any more); C3 2: how the set goes. He is answered 0 O 1, 0 O 0, or
// 0 O 2: there is no place in it. GET /v1/rooms?ver= -> rooms=N others=M (of other versions of the same game) and r0=code|state|set|country|wins-wins|people|name ...
// state: 0 he waits for somebody, 1 there are two, 2 they play. No address is in it. The list is one Durable Object (OpenRooms), that is told by each room only when something of it changes.
//
// Each code is a Durable Object (MatchRoom). If its host stops asking for ROOM_TTL_MS, it goes away by itself.

const PROTO = "2";
const CODE_ALPHABET = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"; // without 0/O nor 1/I
const CODE_LEN = 6;
const ROOM_TTL_MS = 60_000;      // this long without a word of the host: the room is closed
const WRITTEN_MS = 25_000;       // how old what is written of the host's last word may be: see touch()
const LINE_MS = 600_000;         // how often a room is looked at while its host's line is open
const SILENT_MS = 120_000;       // a host's line (tells) asks "are you there?" every 40 s: this long without it, and there is nobody
const MATCHED_KEEP_MS = 120_000; // once they have met it is kept, for another try
const MAX_BODY = 2048;
const WATCHER_KEEP_MS = 30_000;  // who watches is in the list for this long, and asks again
const MAX_WATCHERS = 16;         // in one room (the old way, /v1/watch)
const HALL_MOST = 8;             // in the hall of one
const LINE_MOST = 10;            // in a room with a line, all of them
const HOST_ID = 251;
const BACK_MS = 20_000;          // who has lost his line, and has not said that he leaves, keeps his place for this long
const SAYS_MS = 1_500;           // from one line of who watches to the next
const SAYS_LONG = 130;           // bytes
const LIST_MOST = 50;            // open rooms in one answer
const LIST_KEEPS = 300;          // and in all
const LIST_OF_ONE = 3;           // of the same house
const LIST_OLD_MS = 30 * 60_000; // a room says that it is still there every LINE_MS
const LIST_FRESH_MS = 3_000;     // the list is asked for again only after this

// ---------------------------------------------------------------------------------------
// Tools

function text(lines, status = 200) {
  const body = Object.entries(lines)
    .filter(([, v]) => v !== undefined && v !== null)
    .map(([k, v]) => `${k}=${v}`)
    .join("\n") + "\n";
  return new Response(body, {
    status,
    headers: { "content-type": "text/plain; charset=utf-8", "cache-control": "no-store" },
  });
}

const err = (code, status = 400) => text({ error: code }, status);

function clientIp(request) {
  return request.headers.get("cf-connecting-ip") || "";
}

// Who asks, for the limits: an IPv4 address, or the first half of an IPv6 one, that is of the same house
function whose(ip) {
  if (!ip.includes(":")) return ip;
  const [left, right] = ip.toLowerCase().split("::");
  const a = left ? left.split(":") : [], b = right ? right.split(":") : [];
  const all = right === undefined ? a : [...a, ...Array(Math.max(0, 8 - a.length - b.length)).fill("0"), ...b];
  return all.slice(0, 4).map((g) => g.replace(/^0+(?=.)/, "")).join(":");
}

// Too much in a minute from the same place? (wrangler.toml.) TRIES: a new room, or a code; ASKS: the rest, that goes on while a room is open
async function tooMany(env, path, ip) {
  const limit = path === "/v1/host" || path === "/v1/join" || path === "/v1/watch" || path === "/v1/hall" ? env.TRIES : env.ASKS;
  if (!limit || !path.startsWith("/v1/")) return false;
  return !(await limit.limit({ key: whose(ip) })).success;
}

function normCode(raw) {
  const c = String(raw || "").toUpperCase().replace(/[^A-Z0-9]/g, "");
  if (c.length !== CODE_LEN) return "";
  for (const ch of c) if (!CODE_ALPHABET.includes(ch)) return "";
  return c;
}

function newCode() {
  const bytes = new Uint8Array(CODE_LEN);
  crypto.getRandomValues(bytes);
  let s = "";
  for (const b of bytes) s += CODE_ALPHABET[b & 31];
  return s;
}

function newToken() {
  const bytes = new Uint8Array(16);
  crypto.getRandomValues(bytes);
  return [...bytes].map((b) => b.toString(16).padStart(2, "0")).join("");
}

// What goes to the other player cannot break the lines.
function clean(v, max) {
  return String(v || "").replace(/[\r\n=]/g, " ").trim().slice(0, max);
}

// "ip:port,ip:port", IPv4. What is not that is thrown away.
function cleanEndpoints(v, maxCount) {
  const out = [];
  for (const part of String(v || "").split(",")) {
    const m = /^(\d{1,3})\.(\d{1,3})\.(\d{1,3})\.(\d{1,3}):(\d{1,5})$/.exec(part.trim());
    if (!m) continue;
    const octets = m.slice(1, 5).map(Number);
    const port = Number(m[5]);
    if (octets.some((o) => o > 255) || port < 1 || port > 65535) continue;
    out.push(`${octets.join(".")}:${port}`);
    if (out.length >= maxCount) break;
  }
  return out.join(",");
}

// "[v6]:port,[v6]:port", IPv6: hexadecimal and ':'. The game checks the rest.
function cleanEndpoints6(v, maxCount) {
  const out = [];
  for (const part of String(v || "").split(",")) {
    const m = /^\[([0-9a-fA-F:]{2,39})\]:(\d{1,5})$/.exec(part.trim());
    if (!m) continue;
    const port = Number(m[2]);
    if (port < 1 || port > 65535 || !m[1].includes(":")) continue;
    out.push(`[${m[1].toLowerCase()}]:${port}`);
    if (out.length >= maxCount) break;
  }
  return out.join(",");
}

function peerInfo(form, seen) {
  return {
    name: clean(form.get("name"), 24) || "PLAYER",
    ver: clean(form.get("ver"), 64),
    lan: cleanEndpoints(form.get("lan"), 4),
    pub: cleanEndpoints(form.get("pub"), 2),
    v6: cleanEndpoints6(form.get("v6"), 2),
    nat: clean(form.get("nat"), 16) || "unknown",
    seen: clean(seen, 45),
  };
}

async function readForm(request) {
  const len = Number(request.headers.get("content-length") || "0");
  if (len > MAX_BODY) return null;
  const body = await request.text();
  if (body.length > MAX_BODY) return null;
  return new URLSearchParams(body);
}

function say(ws, what) {
  try { ws.send(what); } catch { /* it has just gone */ }
}
function shut(ws, why) {
  try { ws.close(why, ""); } catch { /* it had gone */ }
}

function room(env, code) {
  return env.ROOMS.get(env.ROOMS.idFromName(code));
}

const game = (ver) => String(ver).replace(/ \d.*$/, "");        // "KOF XI United 0.1.1" -> "KOF XI United"
let lately = { at: 0, rooms: [] };                            // what the list said, for all those who ask here at once

async function openRooms(env, ver, country) {
  const now = Date.now();
  if (now - lately.at > LIST_FRESH_MS) {
    const res = await env.OPEN.get(env.OPEN.idFromName("all")).fetch("https://open/list");
    lately = { at: now, rooms: await res.json() };
  }
  const mine = lately.rooms.filter((r) => r.ver === ver);
  const others = lately.rooms.filter((r) => r.ver !== ver && game(r.ver) === game(ver) && !r.state).length;
  // who waits goes first, then those of the same country, then the last ones that came
  mine.sort((a, b) => !!a.state - !!b.state || (b.from === country) - (a.from === country) || b.since - a.since);
  const out = { rooms: Math.min(mine.length, LIST_MOST), others };
  mine.slice(0, LIST_MOST).forEach((r, i) => {
    out["r" + i] = [r.code, r.state, r.set, r.from, r.won, r.people, r.name].join("|");
  });
  return text(out);
}

// ---------------------------------------------------------------------------------------
// The door: it checks each request and gives it to the room of its code.

export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    const seen = clientIp(request);

    if (await tooMany(env, url.pathname, seen)) return err("too_many", 429);

    if (url.pathname === "/v1/ping" && request.method === "GET") {
      return text({ ok: 1, proto: PROTO, seen });
    }

    const country = /^[A-Z]{2}$/.test((request.cf && request.cf.country) || "") ? request.cf.country : "";

    if (url.pathname === "/v1/rooms" && request.method === "GET") {
      const ver = clean(url.searchParams.get("ver"), 64);
      return ver ? openRooms(env, ver, country) : err("bad_request");
    }

    if (url.pathname === "/v1/host" && request.method === "POST") {
      const form = await readForm(request);
      if (!form) return err("too_large", 413);
      const info = { ...peerInfo(form, seen), from: country };
      if (!info.ver) return err("bad_request");
      // A new code; another one if it is in use.
      for (let attempt = 0; attempt < 5; attempt++) {
        const code = newCode();
        const token = newToken();
        const res = await room(env, code).fetch("https://room/create", {
          method: "POST",
          body: JSON.stringify({ code, token, host: info }),
        });
        if (res.status === 409) continue;
        if (!res.ok) return err("server", 500);
        return text({ code, token, ttl: ROOM_TTL_MS / 1000, seen, proto: PROTO });
      }
      return err("busy", 503);
    }

    if (url.pathname === "/v1/poll" && request.method === "GET") {
      const code = normCode(url.searchParams.get("code"));
      const token = url.searchParams.get("token") || "";
      if (!code || !token) return err("bad_request");
      const live = url.searchParams.get("live") === "1";
      const gone = (url.searchParams.get("gone") || "").slice(0, 200);
      return room(env, code).fetch("https://room/poll", {
        method: "POST",
        body: JSON.stringify({ token, live, gone }),
      });
    }

    if (url.pathname === "/v1/join" && request.method === "POST") {
      const form = await readForm(request);
      if (!form) return err("too_large", 413);
      const code = normCode(form.get("code"));
      if (!code) return err("not_found", 404);
      const info = peerInfo(form, seen);
      if (!info.ver) return err("bad_request");
      return room(env, code).fetch("https://room/join", {
        method: "POST",
        body: JSON.stringify({ guest: info }),
      });
    }

    if (url.pathname === "/v1/watch" && request.method === "POST") {
      const form = await readForm(request);
      if (!form) return err("too_large", 413);
      const code = normCode(form.get("code"));
      if (!code) return err("not_found", 404);
      const info = peerInfo(form, seen);
      if (!info.ver) return err("bad_request");
      return room(env, code).fetch("https://room/watch", {
        method: "POST",
        body: JSON.stringify({ watcher: info }),
      });
    }

    if (url.pathname === "/v1/hall" && request.method === "GET") {
      const code = normCode(url.searchParams.get("code"));
      if (!code) return err("not_found", 404);
      if ((request.headers.get("upgrade") || "").toLowerCase() !== "websocket") return err("bad_request", 426);
      const to = new URL("https://room/hall");
      to.searchParams.set("token", url.searchParams.get("token") || "");
      to.searchParams.set("name", clean(url.searchParams.get("name"), 24).replace(/[\t]/g, " "));
      to.searchParams.set("ver", clean(url.searchParams.get("ver"), 64));
      to.searchParams.set("seen", whose(seen));
      if (url.searchParams.get("tells") === "1") to.searchParams.set("tells", "1");
      if (url.searchParams.get("line") === "1") {
        to.searchParams.set("line", "1");
        for (const k of ["key", "set", "play"]) to.searchParams.set(k, clean(url.searchParams.get(k), 40));
      }
      return room(env, code).fetch(new Request(to, request));
    }

    if (url.pathname === "/v1/close" && request.method === "POST") {
      const form = await readForm(request);
      if (!form) return err("too_large", 413);
      const code = normCode(form.get("code"));
      const token = form.get("token") || "";
      if (!code || !token) return err("bad_request");
      return room(env, code).fetch("https://room/close", {
        method: "POST",
        body: JSON.stringify({ token }),
      });
    }

    if (url.pathname === "/" && request.method === "GET") {
      return new Response("kofxi-match\n", { headers: { "content-type": "text/plain" } });
    }
    return err("not_found", 404);
  },
};

// ---------------------------------------------------------------------------------------
// The room: one Durable Object for each code.

export class MatchRoom {
  constructor(ctx, env) {
    this.ctx = ctx;
    this.env = env;
    this.state = null; // { code, token, host, guest, matchedAt, lastPoll, live, watchers }
    this.loaded = false;
    ctx.setWebSocketAutoResponse(new WebSocketRequestResponsePair("p", "q"));     // "are you there?", without waking
  }

  async load() {
    if (!this.loaded) {
      this.state = (await this.ctx.storage.get("state")) || null;
      this.loaded = true;
    }
    return this.state;
  }

  async save() {
    this.written = this.state.lastPoll;
    await this.ctx.storage.put("state", this.state);
    await this.shows();
  }

  // ---- the list of open rooms ---- it is told when what it says of this one changes; still: that it goes on here
  async shows(still) {
    const s = this.state;
    const entry = s && s.open ? { code: s.code, ver: s.host.ver, from: s.host.from || "", house: whose(s.host.seen), since: s.open.since, name: s.open.name, set: s.open.set,
      state: s.playing || s.live ? 2 : s.guest || s.open.two || (s.line && s.line.seats[0] && s.line.seats[1]) ? 1 : 0, won: s.playing ? s.won || "0-0" : "",
      people: s.line ? Object.keys(s.line.who).length : 1 + (s.open.two ? 1 : 0) + this.people().length } : null;
    const now = JSON.stringify(entry);
    if (!still && now === (s && s.shown || "null")) return;
    if (!entry && !(s && s.shown)) return;
    try {
      const res = await this.env.OPEN.get(this.env.OPEN.idFromName("all")).fetch("https://open/" + (entry ? "put" : "take"), { method: "POST", body: entry ? now : JSON.stringify({ code: s.code }) });
      const there = res.ok && entry;
      if (entry && !there) s.open = null;
      s.shown = there ? now : "";
      await this.ctx.storage.put("state", s);
      for (const ws of this.ctx.getWebSockets("tells")) say(ws, new Uint8Array([0, 79, there ? 1 : entry ? 2 : 0])); // O
    } catch { /* the next time */ }
  }

  // The host has asked again, and nothing else is new. It is only in memory: Cloudflare's free plan has 100,000 writes a day for all the rooms, and when
  // they end no room opens until 00:00 UTC (it was one for each request, one a second). If the object is taken out of memory, what is
  // written is a little older, but always well under ROOM_TTL_MS.
  async touch() {
    if (this.written === undefined || this.state.lastPoll - this.written >= WRITTEN_MS) await this.save();
  }

  async wipe() {
    if (this.state && this.state.open) this.state.open = null, await this.shows();
    if (this.state && this.state.line) this.tell(0, "Z", "");           // it is over: for who does not get the number of the close
    for (const ws of this.ctx.getWebSockets()) shut(ws, 4002);
    this.state = null;
    await this.ctx.storage.deleteAlarm();
    await this.ctx.storage.deleteAll();
  }

  expired(s, now) {
    if (!s) return true;
    if (this.hostHere(now)) return false;
    // Live (they play, and the host goes on asking): like one that waits.
    if (s.live) return now - s.lastPoll > ROOM_TTL_MS;
    if (s.matchedAt) return now - Math.max(s.matchedAt, s.lastPoll || 0) > MATCHED_KEEP_MS;
    return now - s.lastPoll > ROOM_TTL_MS;
  }

  // Is the host's line open? A PC that is switched off, or loses its network, may leave it open for long: the new games are known by what they ask.
  hostHere(now) {
    return this.ctx.getWebSockets("host").some((ws) => {
      if (ws.readyState !== 1) return false;
      const last = this.ctx.getTags(ws).includes("tells") && this.ctx.getWebSocketAutoResponseTimestamp(ws);
      return !last || now - last.getTime() <= SILENT_MS;
    });
  }

  due(s) {
    if (s.live) return s.lastPoll + ROOM_TTL_MS;
    if (s.matchedAt) return Math.max(s.matchedAt, s.lastPoll || 0) + MATCHED_KEEP_MS;
    return s.lastPoll + ROOM_TTL_MS;
  }

  // ---- the hall ----
  people() {
    return this.ctx.getWebSockets("watch").filter((ws) => ws.readyState === 1);
  }

  // Somebody has come to play, or the line has just opened: that he asks now. Only to the games that know it.
  tellNews() {
    for (const ws of this.ctx.getWebSockets("tells")) say(ws, new Uint8Array([0, 71])); // G
  }

  tellHost(without) {
    const list = this.people().filter((ws) => ws !== without).map((ws) => ws.deserializeAttachment());
    const words = new TextEncoder().encode(list.map((p) => `${p.id}\t${p.name}\n`).join(""));
    const all = new Uint8Array(words.length + 2);
    all[1] = 87; // W
    all.set(words, 2);
    for (const ws of this.ctx.getWebSockets("host")) say(ws, all);
  }

  async hall(url) {
    const now = Date.now();
    let s = await this.load();
    if (s && this.expired(s, now)) {
      await this.wipe();
      s = null;
    }
    if (!s) return err("not_found", 404);
    const token = url.searchParams.get("token");
    if (url.searchParams.get("line") === "1") return this.comes(s, url, now);
    const pair = new WebSocketPair();
    if (token) {
      if (token !== s.token) return err("forbidden", 403);
      for (const ws of this.ctx.getWebSockets("host")) shut(ws, 4000);
      this.ctx.acceptWebSocket(pair[1], url.searchParams.get("tells") === "1" ? ["host", "tells"] : ["host"]);
      s.lastPoll = now;
      await this.save();
    } else {
      const seen = url.searchParams.get("seen") || "";
      if (url.searchParams.get("ver") !== s.host.ver) return err("version", 409);
      if ((s.removed || []).includes(seen)) return err("removed", 403);
      if (s.shut) return err("shut", 403);
      const here = this.people().map((ws) => ws.deserializeAttachment());
      if (here.length >= HALL_MOST) return err("busy", 409);
      let id = ((s.lastId || 0) % 250) + 1;
      while (here.some((p) => p.id === id)) id = (id % 250) + 1;
      s.lastId = id;
      await this.save();
      this.ctx.acceptWebSocket(pair[1], ["watch"]);
      pair[1].serializeAttachment({ id, name: url.searchParams.get("name") || "SPECTATOR", seen, said: 0 });
    }
    this.tellHost();
    if (token) this.tellNews();
    await this.ctx.storage.setAlarm(now + ROOM_TTL_MS + 5_000);
    return new Response(null, { status: 101, webSocket: pair[0] });
  }

  // ---- the line ----
  // somebody comes in, or comes back
  async comes(s, url, now) {
    const token = url.searchParams.get("token"), key = url.searchParams.get("key"), seen = url.searchParams.get("seen") || "";
    if (token && token !== s.token) return err("forbidden", 403);
    if (url.searchParams.get("ver") !== s.host.ver) return err("version", 409);
    if (!token && !s.line) return err("not_found", 404);
    if (!token && (s.removed || []).includes(seen)) return err("removed", 403);
    if (!s.line) s.line = { host: HOST_ID, set: Number(url.searchParams.get("set")) & 3, rule: "W", seats: [0, 0], queue: [], who: {}, pair: 0, of: "", code: "", addr: ["", ""], newer: 1, last: -1 };
    const l = s.line, name = url.searchParams.get("name") || "PLAYER";
    let id = token ? HOST_ID : Number(Object.keys(l.who).find((i) => key && l.who[i].key === key) || 0);
    if (!id) {
      if (Object.keys(l.who).length >= LINE_MOST) return err("busy", 409);
      id = ((s.lastId || 0) % 250) + 1;
      while (l.who[id]) id = (id % 250) + 1;
      s.lastId = id;
    }
    const two = new WebSocketPair(), old = this.sockets(id);
    this.ctx.acceptWebSocket(two[1], ["line", "host", "tells"]);
    two[1].serializeAttachment({ id, name, seen, said: 0 });
    for (const ws of old) shut(ws, 4000);
    if (!l.who[id]) {
      l.who[id] = { name, key, is: 0, at: now };
      if (token || url.searchParams.get("play") !== "0") l.queue.push(id);
    }
    l.who[id].gone = 0;
    s.lastPoll = now;
    await this.ctx.storage.setAlarm(now + ROOM_TTL_MS + 5_000);
    await this.turns();
    const side = l.seats.indexOf(id);
    if (side >= 0 && l.addr[1 - side]) this.tell(id, "A", l.addr[1 - side]);
    return new Response(null, { status: 101, webSocket: two[0] });
  }

  sockets(id) {
    return this.ctx.getWebSockets("line").filter((ws) => ws.readyState === 1 && (!id || ws.deserializeAttachment().id === id));
  }

  tell(id, letter, words, from = 0) {
    const body = typeof words === "string" ? new TextEncoder().encode(words) : words, all = new Uint8Array(body.length + 2);
    all[0] = from, all[1] = letter.charCodeAt(0);
    all.set(body, 2);
    for (const ws of this.sockets(id)) say(ws, all);
  }

  // who is out of his seat leaves it to the next one; a pair that was not there gets its number. And all are told
  async turns() {
    const s = this.state, l = s.line;
    if (!s.playing) {
      for (const side of [0, 1]) {
        if (l.seats[side] || !l.queue.length) continue;
        l.seats[side] = l.queue.shift();
        l.newer = side;
      }
      const of = l.seats[0] && l.seats[1] ? l.seats.join() : "";
      if (of !== l.of) {
        l.of = of;
        if (of) l.pair++, l.code = newCode();
        l.addr = ["", ""];
        for (const id of l.seats) if (l.who[id] && l.who[id].is === 2) l.who[id].is = 0;
      }
    }
    await this.save();
    const role = (id) => (l.seats.indexOf(id) >= 0 ? l.seats.indexOf(id) + 1 : l.queue.indexOf(id) >= 0 ? l.queue.indexOf(id) + 3 : 0);
    const all = Object.keys(l.who).map(Number).sort((a, b) => (role(a) || 99) - (role(b) || 99));
    const list = all.map((id) => [id, role(id), l.who[id].gone ? 9 : l.who[id].is, l.who[id].name].join("\t") + "\n").join("");
    for (const id of all) this.tell(id, "L", [l.set, l.rule, s.playing ? 1 : 0, l.of ? l.pair : 0, id, ...(s.won || "0-0").split("-"), l.host, s.open ? 1 : 0, role(id) === 1 || role(id) === 2 ? l.code : ""].join("\t") + "\n" + list);
  }

  // that one is not in his seat nor in the line any more
  out(id) {
    const l = this.state.line;
    l.queue = l.queue.filter((x) => x !== id);
    l.seats = l.seats.map((x) => (x === id ? 0 : x));
  }

  async leaves(id) {
    const l = this.state.line;
    if (!l.who[id]) return;
    if (this.state.playing && l.seats.includes(id)) { l.who[id].gone = 1; return; }       // the other one will say that it is over
    this.out(id);
    delete l.who[id];
    const rest = Object.keys(l.who).map(Number);
    if (!rest.length) return this.wipe();
    if (id === l.host) this.another();
    await this.turns();
  }

  // the host has gone: who came first of those that are left
  another() {
    const s = this.state, l = s.line, rest = Object.keys(l.who).map(Number).filter((i) => !l.who[i].gone);
    if (!rest.length) return;
    l.host = rest.sort((a, b) => l.who[a].at - l.who[b].at)[0];
    if (s.open) s.open.name = l.who[l.host].name;
  }

  // the set is over, or it was left: who goes to the end of the line
  async over() {
    const s = this.state, l = s.line;
    if (!s.playing) return;
    s.playing = false;
    const won = (s.won || "0-0").split("-").map(Number), goal = [1, 3, 5, 10][l.set];
    let w = l.last >= 0 && (!l.set || Math.max(...won) >= goal) ? l.last : won[0] === won[1] ? 1 - l.newer : won[0] > won[1] ? 0 : 1;
    if (l.rule === "H" && l.seats.includes(l.host)) w = l.seats.indexOf(l.host);
    for (const id of Object.keys(l.who).map(Number)) {
      l.who[id].is = 0;
      if (l.who[id].gone) this.out(id), delete l.who[id];
    }
    if (!Object.keys(l.who).length) return this.wipe();
    if (!l.who[l.host]) this.another();
    const loser = l.seats[1 - w];
    if (loser && l.queue.length) this.out(loser), l.queue.push(loser);
    await this.turns();
  }

  async lineSays(ws, msg) {
    const p = ws.deserializeAttachment(), id = p.id, now = Date.now(), s = await this.load();
    if (!s || !s.line || !s.line.who[id]) return;
    const l = s.line, side = l.seats.indexOf(id);
    if (typeof msg !== "string") {
      if (msg.byteLength < 2) return;
      const body = new Uint8Array(msg), to = body[0];
      if (s.playing && side === 0) {                  // the fight
        const all = new Uint8Array(body);
        all[0] = id;
        for (const w of this.sockets()) {
          const other = w.deserializeAttachment().id;
          if (!l.seats.includes(other) && (!to || other === to)) say(w, all);
        }
        return;
      }
      if (body[1] !== 84 || body.length < 3 || body.length > SAYS_LONG || now - p.said < 400) return;       // T
      ws.serializeAttachment({ ...p, said: now });
      if (s.playing) this.tell(l.seats[0], "T", body.slice(2), id);
      else this.tell(0, "t", body.slice(2), id);
      return;
    }
    const n = Number(msg.slice(1));
    switch (msg[0]) {
      case "R":
        if (l.who[id].is === (n & 3)) return;
        l.who[id].is = n & 3;
        return this.turns();
      case "Q":
        if (s.playing && side >= 0) return;
        if (!n) this.out(id);
        else if (side < 0 && !l.queue.includes(id)) l.queue.push(id);
        return this.turns();
      case "N":
        if (s.playing || side < 0 || !l.queue.length) return;
        this.out(id);
        l.who[id].is = 0;
        l.seats[side] = l.queue.shift(), l.newer = side;
        l.queue.push(id);
        return this.turns();
      case "A": {
        const at = msg.indexOf("\n");
        if (side < 0 || at < 0 || Number(msg.slice(1, at)) !== l.pair || msg.length > MAX_BODY) return;
        const i = peerInfo(new URLSearchParams(msg.slice(at + 1)), p.seen);
        l.addr[side] = `pair=${l.pair}\nlan=${i.lan}\npub=${i.pub}\nv6=${i.v6}\nnat=${i.nat}\n`;
        await this.save();
        this.tell(l.seats[1 - side], "A", l.addr[side]);
        return;
      }
      case "Z": {
        const [pair, met] = msg.slice(1).split(" ").map(Number);
        if (s.playing || side < 0 || pair !== l.pair || !l.of) return;
        l.of = "";
        if (!met) {
          const a = l.seats[l.newer], b = l.seats[1 - l.newer];
          this.tell(0, "t", new TextEncoder().encode(`${l.who[a].name} AND ${l.who[b].name} CANNOT CONNECT`.slice(0, 60)));
          this.out(a);
        }
        return this.turns();
      }
      case "F":
        if (s.playing && side < 0) this.tell(l.seats[0], "C", new Uint8Array([id]));
        return;
      case "B":
        await this.leaves(id);
        shut(ws, 1000);
        return;
      case "P":
        if (side < 0) return;
        if (!n) return this.over();
        if (side || s.playing) return;
        s.playing = true, s.won = "0-0", l.last = -1;
        return this.turns();
      case "C": {
        const m = /^C(\d{1,2}) (\d{1,2}) (-?\d)$/.exec(msg);
        if (!m || side || !s.playing) return;
        s.won = `${m[1]}-${m[2]}`, l.last = Number(m[3]);
        return this.turns();
      }
    }
    if (id !== l.host) return;
    if (msg[0] === "E" && !s.playing) {
      l.set = n & 3;
      if (s.open) s.open.set = l.set;
      for (const i of l.seats) if (l.who[i]) l.who[i].is = 0;
      return this.turns();
    }
    if (msg[0] === "U") {
      l.rule = msg[1] === "H" ? "H" : "W";
      return this.turns();
    }
    if (msg[0] === "X" && n !== l.host && l.who[n]) {
      if (s.playing && l.seats.includes(n)) return;
      for (const w of this.sockets(n)) s.removed = [...(s.removed || []), w.deserializeAttachment().seen].slice(-20), shut(w, 4001);
      return this.leaves(n);
    }
    if (msg[0] === "O") return this.opens(msg);
  }

  async opens(msg) {
    const s = this.state, [how, set, two, name] = msg.slice(0, 200).split("\t");
    s.open = how === "O1" ? { set: Number(set) & 3, two: two === "1", name: clean(name, 24) || "PLAYER", since: (s.open && s.open.since) || Date.now() } : null;
    await this.save();
  }

  async webSocketMessage(ws, msg) {
    if (this.ctx.getTags(ws).includes("line")) return this.lineSays(ws, msg);
    const host = this.ctx.getTags(ws).includes("host");
    if (!host) {
      const p = ws.deserializeAttachment();
      const now = Date.now();
      if (typeof msg === "string" || msg.byteLength < 2 || msg.byteLength > SAYS_LONG || now - p.said < SAYS_MS) return;
      ws.serializeAttachment({ ...p, said: now });
      const all = new Uint8Array(msg.byteLength + 1);
      all[0] = p.id;
      all.set(new Uint8Array(msg), 1);
      for (const h of this.ctx.getWebSockets("host")) say(h, all);
      return;
    }
    if (typeof msg !== "string") {
      if (msg.byteLength < 2) return;
      const to = new Uint8Array(msg, 0, 1)[0];
      const what = msg.slice(1);
      for (const w of this.people()) if (!to || w.deserializeAttachment().id === to) say(w, what);
      return;
    }
    const s = await this.load();
    if (!s) return;
    if (msg[0] === "X") {
      for (const w of this.people()) {
        const p = w.deserializeAttachment();
        if (p.id !== Number(msg.slice(1))) continue;
        s.removed = [...(s.removed || []), p.seen].slice(-20);
        shut(w, 4001);
        this.tellHost(w);
      }
    } else if (msg === "S0" || msg === "S1") {
      s.shut = msg === "S0";
      if (s.shut) for (const w of this.people()) shut(w, 4003);
      if (s.shut) this.tellHost();
    } else if (msg === "P0" || msg === "P1") s.playing = msg === "P1", s.won = "0-0";
    else if (msg[0] === "O") return this.opens(msg);
    else if (/^C\d{1,2} \d{1,2}$/.test(msg)) s.won = msg.slice(1).replace(" ", "-");
    else return;
    await this.save();
  }

  async webSocketClose(ws) {
    const tags = this.ctx.getTags(ws), p = ws.deserializeAttachment();
    shut(ws, 1000);
    if (tags.includes("line")) {        // his place is his for a moment
      const s = await this.load();
      if (!s || !s.line || !s.line.who[p.id] || this.sockets(p.id).some((x) => x !== ws)) return;
      s.line.who[p.id].gone = Date.now();
      s.lastPoll = Date.now();
      await this.turns();
      return this.ctx.storage.setAlarm(Date.now() + BACK_MS + 500);
    }
    if (!tags.includes("host")) return this.tellHost(ws);
    const s = await this.load();        // the host may be back: the room is kept for as long as one that waits
    if (!s) return;
    s.lastPoll = Date.now();
    await this.save();
    await this.ctx.storage.setAlarm(s.lastPoll + ROOM_TTL_MS + 5_000);
  }

  async webSocketError(ws) {
    return this.webSocketClose(ws);
  }

  async fetch(request) {
    const path = new URL(request.url).pathname;
    if (path === "/hall") return this.hall(new URL(request.url));
    const msg = await request.json();
    const now = Date.now();
    let s = await this.load();
    if (s && this.expired(s, now)) {
      await this.wipe();
      s = null;
    }

    if (path === "/create") {
      if (s) return new Response("taken", { status: 409 });
      this.state = { code: msg.code, token: msg.token, host: msg.host, guest: null, matchedAt: 0, lastPoll: now };
      await this.save();
      await this.ctx.storage.setAlarm(now + ROOM_TTL_MS + 5_000);
      return new Response("ok");
    }

    if (path === "/poll") {
      if (!s) return err("expired", 410);
      if (msg.token !== s.token) return err("forbidden", 403);
      s.lastPoll = now;
      if (msg.live) {
        // They play: who has asked to watch lately.
        const news = !s.live;
        s.live = true;
        s.watchers = (s.watchers || []).filter((w) => now - w.at <= WATCHER_KEEP_MS);
        await (news ? this.save() : this.touch());
        const out = { state: "live", watchers: s.watchers.length };
        s.watchers.forEach((w, i) => {
          out["w" + i] = [w.id, w.name, w.lan, w.pub, w.v6].join("|");
        });
        return text(out);
      }
      let news = false;
      // Who came has left before the match: the room is open again. Only that one, for another may have come since.
      if (msg.gone && s.guest && msg.gone === [s.guest.lan, s.guest.pub, s.guest.v6].map((x) => String(x || "").slice(0, 60)).join("|")) {
        s.guest = null;
        s.matchedAt = 0;
        news = true;
      }
      await (news ? this.save() : this.touch());
      if (!s.guest) return text({ state: "waiting", ttl: ROOM_TTL_MS / 1000 });
      const g = s.guest;
      return text({ state: "matched", name: g.name, ver: g.ver, lan: g.lan, pub: g.pub, v6: g.v6, nat: g.nat, seen: g.seen });
    }

    if (path === "/join") {
      if (!s) return err("not_found", 404);
      if (s.live || s.playing) return err("busy", 409);  // they play already
      const g = msg.guest;
      if (g.ver !== s.host.ver) return text({ error: "version", ver: s.host.ver }, 409);
      // A second one can only be the same one again (from the same IP).
      if (s.guest && s.guest.seen !== g.seen) return err("busy", 409);
      s.guest = g;
      if (!s.matchedAt) s.matchedAt = now;
      await this.save();
      await this.ctx.storage.setAlarm(now + MATCHED_KEEP_MS + 5_000);
      this.tellNews();
      const h = s.host;
      return text({ state: "ok", name: h.name, ver: h.ver, lan: h.lan, pub: h.pub, v6: h.v6, nat: h.nat, seen: h.seen });
    }

    if (path === "/watch") {
      if (!s) return err("not_found", 404);
      const w = msg.watcher;
      if (w.ver !== s.host.ver) return text({ error: "version", ver: s.host.ver }, 409);
      if (!s.live) return err("not_started", 409);
      s.watchers = (s.watchers || []).filter((x) => now - x.at <= WATCHER_KEEP_MS && !(x.seen === w.seen && x.pub === w.pub && x.lan === w.lan));
      if (s.watchers.length >= MAX_WATCHERS) return err("busy", 409);
      const id = newToken().slice(0, 8);
      s.watchers.push({ id, name: w.name.replace(/\|/g, "/"), lan: w.lan, pub: w.pub, v6: w.v6, seen: w.seen, at: now });
      await this.save();
      const h = s.host;
      return text({ state: "ok", id, name: h.name, ver: h.ver, lan: h.lan, pub: h.pub, v6: h.v6, nat: h.nat });
    }

    if (path === "/close") {
      if (s && msg.token === s.token) await this.wipe();
      return text({ ok: 1 });
    }

    return err("not_found", 404);
  }

  async alarm() {
    const s = await this.load();
    const now = Date.now();
    if (!s || this.expired(s, now)) {
      await this.wipe();
      return;
    }
    // It is alive: to be seen again when its time comes. Never in the past: with the hall open and a host who does not ask (they play), due() is long
    // gone, and the alarm would sound again at once, without end. Each time is a request: that spent the free plan's 100,000 of the day (30 Dec 2026: 106,990, with some 2,000 of players).
    if (s.line) {
      let soon = 0;
      if (s.playing && s.line.seats.every((id) => !s.line.who[id] || (s.line.who[id].gone && now - s.line.who[id].gone >= BACK_MS))) await this.over();      // the two have gone without a word
      for (const id of Object.keys(s.line.who).map(Number)) {
        const gone = s.line.who[id].gone;
        if (!gone) continue;
        if (now - gone >= BACK_MS) {
          await this.leaves(id);
          if (!this.state) return;
        }
        else soon = Math.max(1_000, BACK_MS - (now - gone) + 500);
      }
      if (soon || !this.hostHere(now)) {
        await this.ctx.storage.setAlarm(now + (soon || 10_000));
        return;
      }
    }
    if (s.open) await this.shows(true);
    await this.ctx.storage.setAlarm(this.hostHere(now) ? now + LINE_MS : Math.max(this.due(s) + 5_000, now + ROOM_TTL_MS));
  }
}

// ---------------------------------------------------------------------------------------
// The list of the open rooms: one Durable Object for all. Each room is a row, written only when it changes.

export class OpenRooms {
  constructor(ctx) {
    this.ctx = ctx;
  }

  async fetch(request) {
    const path = new URL(request.url).pathname;
    const now = Date.now();
    if (!this.rooms) this.rooms = await this.ctx.storage.list({ prefix: "r" });
    for (const [key, r] of this.rooms) {
      if (now - r.at <= LIST_OLD_MS) continue;
      this.rooms.delete(key);
      await this.ctx.storage.delete(key);
    }
    if (path === "/list") return Response.json([...this.rooms.values()].map(({ house, at, ...r }) => r));
    const msg = await request.json();
    const key = "r" + msg.code;
    if (path === "/take") {
      if (this.rooms.delete(key)) await this.ctx.storage.delete(key);
      return new Response("ok");
    }
    if (!this.rooms.has(key) && (this.rooms.size >= LIST_KEEPS || [...this.rooms.values()].filter((r) => r.house === msg.house).length >= LIST_OF_ONE)) return new Response("full", { status: 409 });
    const r = { ...msg, at: now };
    this.rooms.set(key, r);
    await this.ctx.storage.put(key, r);
    return new Response("ok");
  }
}
