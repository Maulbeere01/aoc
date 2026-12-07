solve1(Input, X, Y) :-
    split_string(Input, "\n", "\n", Lines),
    words(Lines, Instructions),
    writeln(Instructions),
    where_is(Instructions, "SHOVEL", X, Y).

contains(H, [H|_]).

contains(X, [_|T]) :-
    contains(X, T).

parse_xy(Coords, X, Y) :-
    split_string(Coords, ",", "+", [CoordsX,CoordsY]),
    number_string(X, CoordsX),
    number_string(Y, CoordsY).

where_is(Instructions, Name, X, Y) :-
    contains([Name, "is", "at", Pos], Instructions),
    parse_xy(Pos, X, Y).

where_is(Instructions, Name, X, Y) :-
    contains([Name, "is", Offset, "from", Other], Instructions),
    where_is(Instructions, Other, OtherX, OtherY),
    parse_xy(Offset, DX, DY),
    X is OtherX + DX,
    Y is OtherY + DY.

where_is(Instructions, Name, X, Y) :-
    contains([Name, "is", "between", A, "and", B], Instructions),
    where_is(Instructions, A, AX, AY),
    where_is(Instructions, B, BX, BY),
    X is (AX + BX) // 2,
    Y is (AY + BY) // 2.

words([], []).

words([H|T], [Words|T2]) :-
    split_string(H, " ", " ", Words),
    words(T, T2).

