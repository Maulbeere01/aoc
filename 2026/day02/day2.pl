solve_part_1(Input, Result) :-
    string_chars(Input, List),
    solve(List, r, Result).

solve([], _, 0).

solve([H|T], CurrentColor, Result) :-
    travel(CurrentColor, H, Cost),
    solve(T, H, ResultRest),
    Result is ResultRest + Cost.

next(r, o).
next(o, y).
next(y, g).
next(g, b).
next(b, v).
next(v, r).

travel(From, To, Cost) :-
    next(From, Next),
    go_to(Next, To, CostNext),
    Cost is CostNext + 1.

go_to(Color, Color, 0) :- !.

go_to(From, To, Cost) :-
    next(From, Next),
    go_to(Next, To, CostNext),
    Cost is CostNext + 1.

solve_part_2(Input, Result) :-
    string_chars(Input, List),
    solve2(List, [r, v, b, g, y, o], r, Result).

solve2(_, [], _, 0).

solve2(L, [H|T], LastColor, Result) :-
    count_occur(L, H, 0),
    !,
    solve2(L, T, LastColor, Result).

solve2(L, [H|T], LastColor, Result) :-
    count_occur(L, H, Count),
    travel(LastColor, H, SwitchCost),
    solve2(L, T, H, ResultRest),
    Result is ResultRest + SwitchCost + ((Count - 1) * 6).

count_occur([], _, 0).

count_occur([H|T], H, Count) :-
    !,
    count_occur(T, H, CountRest),
    Count is CountRest + 1.

count_occur([_|T], C, Count) :-
    count_occur(T, C, Count).