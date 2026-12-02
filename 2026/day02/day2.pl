solve_part_1(Input, Result) :-
    string_chars(Input, List),
    solve(List, r, 0, Result).

solve([], _, Akk, Akk).

solve([H|T], CurrentColor, Akk, Result) :-
    travel(CurrentColor, H, Cost),
    NAkk is Akk + Cost,
    solve(T, H, NAkk, Result).

next(r, o).
next(o, y).
next(y, g).
next(g, b).
next(b, v).
next(v, r).

travel(From, To, Cost) :-
    next(From, Next),
    go_to(Next, To, 1, Cost).

go_to(Color, Color, Akk, Akk) :- !.

go_to(From, To, Akk, Cost) :-
    next(From, Next),
    NAkk is Akk + 1,
    go_to(Next, To, NAkk, Cost).

solve_part_2(Input, Result) :-
    string_chars(Input, List),
    solve2(List, [r, v, b, g, y, o], r, 0, Result).

solve2(_, [], _, Akk, Akk).

solve2(L, [H|T], LastColor, Akk, Result) :-
    count_occur(L, H, 0, 0),
    !,
    solve2(L, T, LastColor, Akk, Result).

solve2(L, [H|T], LastColor, Akk, Result) :-
    count_occur(L, H, 0, Count),
    travel(LastColor, H, SwitchCost),
    NAkk is Akk + SwitchCost + ((Count - 1) * 6),
    solve2(L, T, H, NAkk, Result).

count_occur([], _, Akk, Akk).

count_occur([H|T], H, Akk, Count) :-
    !,
    NAkk is Akk + 1,
    count_occur(T, H, NAkk, Count).

count_occur([_|T], C, Akk, Count) :-
    count_occur(T, C, Akk, Count).