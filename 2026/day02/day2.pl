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