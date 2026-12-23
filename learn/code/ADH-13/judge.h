// judge.h: a pretend judge that lives inside the same program, so an interactive solution can be tested like any other.
// The solution talks to `in` and `out` exactly as it would talk to cin and cout. The judge sees a line only after the
// solution has FLUSHED it, and a reply becomes readable only after the judge has produced it.
#pragma once
#include <bits/stdc++.h>

class LocalJudge {
public:
    // The handler receives each complete line the solution has flushed and returns the lines the judge answers with.
    using Handler = std::function<std::vector<std::string>(const std::string&)>;

private:
    struct OutBuf : std::streambuf {
        LocalJudge& judge;
        std::string pending;                                 // written, but not flushed yet
        explicit OutBuf(LocalJudge& j) : judge(j) {}
        int overflow(int c) override {
            if (c != EOF) pending.push_back(static_cast<char>(c));
            return c;
        }
        std::streamsize xsputn(const char* s, std::streamsize n) override {
            pending.append(s, static_cast<size_t>(n));
            return n;
        }
        int sync() override {
            ++judge.flushes;
            std::string text;
            text.swap(pending);
            judge.deliver(text);
            return 0;
        }
    };
    struct InBuf : std::streambuf {
        LocalJudge& judge;
        std::string data;
        size_t next = 0;
        char current = 0;
        explicit InBuf(LocalJudge& j) : judge(j) {}
        int underflow() override {
            if (next >= data.size()) {                       // nothing to read: a real program would wait for ever
                judge.starved = true;
                return EOF;
            }
            current = data[next++];
            setg(&current, &current, &current + 1);
            return static_cast<unsigned char>(current);
        }
    };

    Handler handler_;
    OutBuf outBuf_;
    InBuf inBuf_;
    std::string partial_;

    void deliver(const std::string& text) {
        partial_ += text;
        size_t eol;
        while ((eol = partial_.find('\n')) != std::string::npos) {
            std::string line = partial_.substr(0, eol);
            partial_.erase(0, eol + 1);
            ++lines;
            transcript.push_back("> " + line);
            for (const std::string& reply : handler_(line)) send(reply);
        }
    }

public:
    std::istream in;
    std::ostream out;
    int lines = 0;                                           // complete lines the judge has received
    int flushes = 0;                                         // times the solution flushed
    bool starved = false;                                    // the solution tried to read a reply that never came
    std::vector<std::string> transcript;                     // "> " = solution to judge, "< " = judge to solution

    explicit LocalJudge(Handler h) : handler_(std::move(h)), outBuf_(*this), inBuf_(*this), in(&inBuf_), out(&outBuf_) {
        in.tie(&out);                                        // like cin and cout: reading flushes the output first
    }
    void send(const std::string& line) {
        inBuf_.data += line + "\n";
        transcript.push_back("< " + line);
    }
    void tie(bool on) { in.tie(on ? &out : nullptr); }       // cin.tie(nullptr) is part of many fast-input preambles
};
