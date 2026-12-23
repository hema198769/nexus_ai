const CORS_HEADERS = {
  'Access-Control-Allow-Origin': '*',
  'Access-Control-Allow-Methods': 'GET, POST, OPTIONS',
  'Access-Control-Allow-Headers': 'Content-Type',
};

const DEVICE_META = {
  1: { id: 1, name: 'Living Room Light', deviceType: 'LIGHT', deviceMode: 'VIRTUAL' },
  2: { id: 2, name: 'Bedroom Fan', deviceType: 'FAN', deviceMode: 'VIRTUAL' },
};

export function OPTIONS() {
  return new Response(null, { status: 204, headers: CORS_HEADERS });
}

export async function POST(request) {
  try {
    const url = new URL(request.url);
    const queryId = url.searchParams.get('id');
    const pathMatch = url.pathname.match(/\/api\/devices\/(\d+)\/command/);
    const id = Number(queryId || (pathMatch ? pathMatch[1] : NaN));

    if (!DEVICE_META[id]) {
      return Response.json({ error: 'Device not found' }, { status: 404, headers: CORS_HEADERS });
    }

    const body = await request.json();
    const status = String(body?.status || '').toUpperCase() === 'ON' ? 'ON' : 'OFF';

    return Response.json(
      {
        ...DEVICE_META[id],
        status,
        updatedAt: new Date().toISOString(),
      },
      { headers: CORS_HEADERS }
    );
  } catch (err) {
    console.error('device-command error:', err);
    return Response.json({ error: 'Invalid command payload' }, { status: 400, headers: CORS_HEADERS });
  }
}
