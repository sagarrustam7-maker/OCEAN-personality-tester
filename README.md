I built a Big Five (OCEAN) personality tester in C++ through vibe coding.

The questions and 1–5 rating system are taken from the public-domain IPIP 50-Item Big-Five Factor Markers.

OCEAN stands for:

Openness to experience

Conscientiousness

Extraversion (sociability)

Agreeableness

Neuroticism (tendency toward negative emotions)

These traits shape how people behave, feel, and think, making the test a useful tool for self-understanding. The program itself works as intended—it asks all 50 questions, accepts and validates answers, calculates the reverse-coded scores, and prints the final results.

Asking for the user's name right at the start might feel abrupt, but that was an intentional design choice: once someone enters their name, they're psychologically more committed to finishing all 50 questions.

However, the test itself has natural limitations:

People can answer inaccurately due to self-bias.

Traits can shift over time, though roughly 40–60% is considered hereditary.

Current mood and environment can affect the score.

A 1–5 scale can oversimplify nuance. For example, when asked how often I give time to others, I pictured my close friends and rated it a 5—even though I don't give the same time to people outside my circle.

Even with these imperfections, it's still a fun and informative way to reflect on yourself, as long as you treat the score as an estimate rather than a fixed label.

Tip: Copy and paste your final results into your personal AI assistant for a deeper breakdown.

(This text is also edited by an AI based on my original.)
 
The AI I used to build this project is Gemini's helium model (low thinking level), Google Search to find the websites about personality testing methods and VS Code's Copilot for small tweaks. 
