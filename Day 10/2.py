import heapq

with open("input.txt", "r") as f:
    ss = [s.splitlines() for s in f.read().strip().split("\n\n")]

t = 1
for r in ss:
    g = { ( x, y ): c
          for y, r in enumerate( r )
          for x, c in enumerate( r.strip( '\n' ) )
          if c != '#' }

    q = list( ( x, y )
              for ( x, y ), c in g.items()
              if c == 'S' )
    d = { p: 0 for p in q }
    while q:
        ( x, y ) = q.pop( 0 )
        for n in ( ( x - 1, y ), ( x, y - 1 ), ( x, y + 1 ), ( x + 1, y ) ):
            if n in g and n not in d:
                q.append( n )
                d[ n ] = d[ ( x, y ) ] + 1

    b = tuple( ( x, y )
               for ( x, y ), c in g.items()
               if c == '@' )
    q = [ ( 0, 0, b ) ]
    v = { b: 0 }
    while q:
        _, c, b = heapq.heappop( q )
        if all( g[ p ] == 'S' for p in b ):
            t *= c
            break
        for dx, dy in ( ( -1, 0 ), ( 1, 0 ), ( 0, -1 ), ( 0, 1 ) ):
            n = tuple( ( x + dx, y + dy ) if ( x + dx, y + dy ) in g else ( x, y )
                       for x, y in b )
            u = c + 1
            if n not in v or v[ n ] > u:
                e = max( d[ p ] for p in n )
                heapq.heappush( q, ( u + e, u, n ) )
                v[ n ] = u

print( t )