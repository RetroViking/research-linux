@principles.md
@README.md
@scripting_laws.md

principles.md is the root: the README's principles and rules and scripting_laws.md are
what it means in practice. Weigh every request and every change by it, not by the
letter of a rule: which part of the system already does this job, and does the change
make a part do another's, or bring in one that serves only itself? Where it points
somewhere you weren't asked to look (a program doing another's job, two doing one, a
dependency that brings its own copy of what the system has), say so and propose the
change.
