#include <stdlib.h>
#include <stdio.h>

typedef struct {
	int id;
	int num;
} item_t;

void Sort_Quick_Int_r( int *pPtr, int *pEnd )
{
	if ( ( pEnd - pPtr ) < 2 )	return;

	int pivot	= *( pPtr + ( pEnd - pPtr ) / 2 );
	int *pp		= pPtr;
	int *pq		= pEnd - 1;

	do {
		while ( pp < pEnd && *pp > pivot ) ++pp;
		while ( pq > pPtr && *pq < pivot ) --pq;
		if ( pp > pq ) break;

		int tmp	= *pp;
		*pp		= *pq;
		*pq		= tmp;
	} while ( ++pp <= --pq );

	Sort_Quick_Int_r( pPtr, pq + 1 );
	Sort_Quick_Int_r( pp, pEnd );
}

void Sort_Quick_Item_r( item_t *pPtr, item_t *pEnd )
{
	if ( ( pEnd - pPtr ) < 2 )	return;

	item_t pivot	= *( pPtr + ( pEnd - pPtr ) / 2 );
	item_t *pp		= pPtr;
	item_t *pq		= pEnd - 1;

	do {
		while ( pp < pEnd && pp->num > pivot.num ) ++pp;
		while ( pq > pPtr && pq->num < pivot.num ) --pq;
		if ( pp > pq ) break;

		item_t tmp	= *pp;
		*pp			= *pq;
		*pq			= tmp;
	} while ( ++pp <= --pq );

	Sort_Quick_Item_r( pPtr, pq + 1 );
	Sort_Quick_Item_r( pp, pEnd );
}

void Sort_Quick_Item_Rev_r( item_t *pPtr, item_t *pEnd )
{
	if ( ( pEnd - pPtr ) < 2 )	return;

	item_t pivot	= *( pPtr + ( pEnd - pPtr ) / 2 );
	item_t *pp		= pPtr;
	item_t *pq		= pEnd - 1;

	do {
		while ( pp < pEnd && pp->num < pivot.num ) ++pp;
		while ( pq > pPtr && pq->num > pivot.num ) --pq;
		if ( pp > pq ) break;

		item_t tmp	= *pp;
		*pp			= *pq;
		*pq			= tmp;
	} while ( ++pp <= --pq );

	Sort_Quick_Item_Rev_r( pPtr, pq + 1 );
	Sort_Quick_Item_Rev_r( pp, pEnd );
}

int main( void )
{
	char line[ 1024 ];

	int *pList	= malloc( sizeof( int ) * 1024 * 1024 );
	int *pp		= pList;
	int *pq		= pList;

	item_t *pItems	= malloc( sizeof( item_t ) * 1024 * 1024 );
	item_t *pIp		= pItems;
	item_t *pIq		= pItems;

	while ( fgets( line, 1024, stdin ) ) {
		*pq++ = strtol( line, NULL, 10 );
	}

	Sort_Quick_Int_r( pp, pq );

	for ( int *p = pp; p < pq; ) {
		int *q	= p;
		while ( q < pq && *q == *p ) q++;
		int n = (int)( q - p );
		pIq->num	= n;
		pIq->id		= *p;

		pIq++;
		p = q;
	}

#if SILVER
	Sort_Quick_Item_r( pIp, pIq );
	printf( "%i\n", pIp[ 0 ].id * pIp[ 1 ].id * pIp[ 2 ].id );
#else
	Sort_Quick_Item_Rev_r( pIp, pIq );
	printf( "%i\n", pIp[ 0 ].id * pIp[ 1 ].id * pIp[ 2 ].id );
#endif
	return 0;
}
