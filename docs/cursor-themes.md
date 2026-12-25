# Pointer themes

The text `cursorkit` reads (`modules/cursor`), how it is drawn, and when a pointer is being shaken.

## The text

A theme is lines. `#` starts a comment; a line whose first word starts with
`R"` or `)` is skipped, so a theme can be kept as a C++ raw string and
`#include`d where it is drawn (`modules/window` carries the Luban theme so).

```
shape <name> <hotspot x> <hotspot y>          # a shape, then its paths, painted in order
body    M x y  L x y  Q cx cy x y  Z ...       # the outline's colour, the fill's inside it
accent  M ...                                  # the accent, only where the last body is filled
outline M ...                                  # the outline's colour as it is (a mark)
fill    M ...                                  # the fill's colour as it is
alias <name> <shape>                           # another name for a shape (an X cursor name)
```

Coordinates are units of a 24-unit grid: 24 of them are the nominal size, and
a shape may reach past it (the image is as big as the shape reaches). A path is
closed contours -- `M` starts one, `L` a line, `Q` a quadratic curve, `Z` closes
it -- filled by the nonzero rule, so a hole runs the other way round.

A **body** is drawn twice: in the outline's colour, then in the fill's, inset
by the outline's width (`Style::stroke`, 1 unit; bolder for a pointer grown
to be found). So a shape is drawn once and its outline is even everywhere.

## Drawing

Each pixel is 8 x 8 samples; a path covers the samples inside it. The colours
(`Style`) are given, not part of the theme: the outline `#1b1e25`, the fill
white and the accent `#5e9cff` unless said. Images are ARGB with straight alpha;
an Xcursor file holds them premultiplied, as Xcursor(3) says.

## The shake

`Shake` is told every move. Within the last 0.6 s, the direction turned back at
least four times (horizontally or vertically, each time for at least 8 px),
faster than 1800 px a second on average and over more than 700 px: someone is
looking for the pointer. A circle, a straight move however fast, or a hand's
tremor is not a shake. A press, a locked or a hidden pointer resets it.
