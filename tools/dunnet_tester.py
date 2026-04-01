#!/usr/bin/env python3
import argparse
import os
import re
import select
import subprocess
import shlex
import sys
import time

PROMPT_RE = re.compile(
    r"(?:^|\n)(?:> ?|\$ ?|ftp> ?|A> ?|login: ?|password: ?|Password: ?|"
    r"Username: ?|Enter a new time: ?)$"
)

CAPTURE_PATTERNS = {
    "combination": re.compile(r"The combination is ([0-9]{3})"),
}

QUESTION_ANSWERS = {
    "What is your password on the machine called 'pokey'?": "robert",
    "What password did you use during anonymous ftp to gamma?": "{{ftp_password}}",
    "Excluding the endgame, how many places are there where you can put\n"
    "treasures for points?": "4",
    "What is your login name on the 'endgame' machine?": "toukmond",
    "What is the nearest whole dollar to the price of the shovel?": "20",
    "What is the name of the bus company serving the town?": "mobytours",
    "Give either of the two last names in the mailroom, other than your own.": "collier",
    "What cartoon character is on the towel?": "snoopy",
    "What is the last name of the author of EMACS?": "stallman",
    "How many megabytes of memory is on the CPU board for the Vax?": "2",
    "Which street in town is named after a U.S. state?": "vermont",
    "How many pounds did the weight weigh?": "10",
    "Name the STREET which runs right over the subway stop.": "fourth",
    "How many corners are there in town (excluding the one with the Post Office)?": "24",
    "What type of bear was hiding your key?": "grizzly",
    "Name either of the two objects you found by digging.": "cpu",
    "What network protocol is used between pokey and gamma?": "tcp/ip",
}


def load_case(path):
    commands = []
    with open(path, "r", encoding="utf-8") as f:
        for raw in f:
            line = raw.strip()
            if not line or line.startswith("#"):
                continue
            commands.append(line)
    return commands


class Runner:
    def __init__(self, argv, env=None):
        self.argv = argv
        self.env = env or {}
        self.vars = {"ftp_password": "worms"}
        self._sent = []
        self._answered_questions = set()
        self.last_output = ""
        self.full_output = ""

    def _expand(self, text):
        def repl(m):
            key = m.group(1)
            if key not in self.vars and key in CAPTURE_PATTERNS:
                m2 = CAPTURE_PATTERNS[key].search(self.full_output)
                if m2:
                    self.vars[key] = m2.group(1)
            if key not in self.vars:
                tail = self.full_output.strip().splitlines()[-10:]
                recent = self._sent[-5:]
                msg = "Unknown variable {!r}. Last output:\n{}".format(
                    key, "\n".join(tail)
                )
                if recent:
                    msg += "\nRecent commands:\n" + "\n".join(recent)
                raise MissingVarError(key, msg)
            return self.vars[key]

        return re.sub(r"\{\{([^}]+)\}\}", repl, text)

    def _capture(self, output):
        for name, pat in CAPTURE_PATTERNS.items():
            if name in self.vars:
                continue
            m = pat.search(output)
            if m:
                self.vars[name] = m.group(1)

    def _find_questions(self, output):
        results = []
        needle = "Your question is:"
        start = 0
        while True:
            idx = output.find(needle, start)
            if idx == -1:
                break
            after = output[idx + len(needle) :]
            lines = after.splitlines()
            if len(lines) >= 2:
                question = lines[1]
                results.append(question)
            start = idx + len(needle)
        return results

    def _answer_for(self, question):
        if question not in QUESTION_ANSWERS:
            return None
        answer = QUESTION_ANSWERS[question]
        return self._expand(answer)

    def _read_until_prompt(self, proc, timeout=1.5):
        buf = ""
        start = time.monotonic()
        while True:
            if PROMPT_RE.search(buf):
                return buf
            if proc.poll() is not None:
                return buf
            now = time.monotonic()
            if now - start > timeout:
                return buf
            rlist, _, _ = select.select([proc.stdout], [], [], 0.1)
            if not rlist:
                continue
            chunk = os.read(proc.stdout.fileno(), 4096)
            if not chunk:
                self.last_output = buf
                return buf
            buf += chunk.decode("utf-8", errors="replace")
            self.last_output = buf

    def _send(self, proc, line):
        try:
            proc.stdin.write(line + "\n")
            proc.stdin.flush()
            self._sent.append(line)
        except BrokenPipeError as exc:
            tail = self.last_output.strip().splitlines()[-10:]
            recent = self._sent[-5:]
            msg = "Process exited while sending: {}\nLast output:\n{}".format(
                line, "\n".join(tail)
            )
            if recent:
                msg += "\nRecent commands:\n" + "\n".join(recent)
            raise RuntimeError(msg) from exc

    def run(self, commands):
        env = os.environ.copy()
        env.update(self.env)
        proc = subprocess.Popen(
            self.argv,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            env=env,
            bufsize=0,
        )
        transcript = []
        out = self._read_until_prompt(proc)
        transcript.append(out)
        self.full_output += out
        self._capture(out)
        self._auto_answer(proc, transcript, out)

        for idx, raw in enumerate(commands):
            try:
                line = self._expand(raw)
            except MissingVarError as exc:
                raise MissingVar(exc.var, exc.msg, "".join(transcript),
                                 list(self._sent), idx) from exc
            self._send(proc, line)
            out = self._read_until_prompt(proc)
            transcript.append(out)
            self.full_output += out
            self._capture(out)
            self._auto_answer(proc, transcript, out)

        try:
            proc.stdin.close()
        except Exception:
            pass
        tail = self._read_until_prompt(proc, timeout=0.5)
        if tail:
            transcript.append(tail)
            self.full_output += tail
        proc.wait(timeout=2)
        return "".join(transcript), list(self._sent)

    def _auto_answer(self, proc, transcript, output):
        questions = self._find_questions(output)
        for question in questions:
            if question in self._answered_questions:
                continue
            answer = self._answer_for(question)
            if not answer:
                continue
            self._answered_questions.add(question)
            self._send(proc, f"answer {answer}")
            out = self._read_until_prompt(proc)
            transcript.append(out)
            self._capture(out)


def normalize_output(text, sent_lines):
    text = text.replace("\r\n", "\n")
    sent = {s.strip().lower() for s in sent_lines}
    out_lines = []
    for line in text.splitlines():
        raw = line.strip()
        if not raw:
            continue
        if raw.lower() in sent:
            continue
        if raw in {">", "$", "ftp>", "A>", "login:", "password:"}:
            continue
        if raw.startswith(">"):
            continue
        if raw.startswith("$"):
            continue
        if raw.startswith("ftp>"):
            continue
        if raw.startswith("A>"):
            continue
        if raw.startswith("login:") or raw.startswith("password:"):
            continue
        if raw.startswith("Enter a new time:"):
            continue
        if raw.startswith("Creating directory:") and "Permission denied" in raw:
            continue
        if raw.startswith("Your question is:"):
            continue
        if raw in QUESTION_ANSWERS:
            out_lines.append("<question>")
            continue
        if raw.startswith("No more questions, just do"):
            out_lines.append("<question>")
            continue
        raw = re.sub(
            r"The combination is [0-9]{3}",
            "The combination is <combination>",
            raw,
        )
        out_lines.append(raw)
    return "\n".join(out_lines) + "\n"


class MissingVarError(Exception):
    def __init__(self, var, msg):
        super().__init__(msg)
        self.var = var
        self.msg = msg


class MissingVar(Exception):
    def __init__(self, var, msg, transcript, sent, idx):
        super().__init__(msg)
        self.var = var
        self.msg = msg
        self.transcript = transcript
        self.sent = sent
        self.idx = idx


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("case", help="Path to test case file.")
    ap.add_argument("impl_a", help="Command for implementation A.")
    ap.add_argument("impl_b", help="Command for implementation B.")
    ap.add_argument(
        "--no-squelch",
        action="store_true",
        help="Print raw transcripts for both implementations.",
    )
    args = ap.parse_args()

    commands = load_case(args.case)

    a_cmd = shlex.split(args.impl_a)
    b_cmd = shlex.split(args.impl_b)

    a_runner = Runner(a_cmd)
    b_runner = Runner(b_cmd)

    missing = None
    try:
        a_out, a_sent = a_runner.run(commands)
    except MissingVar as exc:
        missing = exc
        a_out, a_sent = exc.transcript, exc.sent
    if missing:
        b_out, b_sent = b_runner.run(commands[:missing.idx])
    else:
        b_out, b_sent = b_runner.run(commands)

    a_norm = normalize_output(a_out, a_sent)
    b_norm = normalize_output(b_out, b_sent)

    if args.no_squelch:
        sys.stdout.write("=== impl-a (raw) ===\n")
        sys.stdout.write(a_out)
        if not a_out.endswith("\n"):
            sys.stdout.write("\n")
        sys.stdout.write("=== impl-b (raw) ===\n")
        sys.stdout.write(b_out)
        if not b_out.endswith("\n"):
            sys.stdout.write("\n")

    if missing:
        sys.stdout.write(
            "NOTE: stopped before command {} due to missing var {}.\n"
            "Comparing outputs up to that point.\n".format(
                missing.idx + 1, missing.var
            )
        )

    if a_norm == b_norm:
        print("PASS: outputs match after normalization")
        return 0

    import difflib

    diff = difflib.unified_diff(
        a_norm.splitlines(),
        b_norm.splitlines(),
        fromfile="impl-a",
        tofile="impl-b",
        lineterm="",
    )
    sys.stdout.write("\n".join(diff) + "\n")
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
