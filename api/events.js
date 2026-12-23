const CORS_HEADERS = {
  'Access-Control-Allow-Origin': '*',
  'Access-Control-Allow-Methods': 'GET, POST, OPTIONS',
  'Access-Control-Allow-Headers': 'Content-Type',
};

const COMMAND_MAP = {
  OPEN_PALM: { command: 'LIGHT_ON', targetType: 'LIGHT', targetStatus: 'ON' },
  CLOSED_FIST: { command: 'LIGHT_OFF', targetType: 'LIGHT', targetStatus: 'OFF' },
  THUMBS_UP: { command: 'FAN_ON', targetType: 'FAN', targetStatus: 'ON' },
  THUMBS_DOWN: { command: 'FAN_OFF', targetType: 'FAN', targetStatus: 'OFF' },
};

export function OPTIONS() {
  return new Response(null, { status: 204, headers: CORS_HEADERS });
}

export function GET() {
  // Vercel Functions are stateless across invocations; durable event history
  // is persisted in browser localStorage unless connected to an external DB.
  return Response.json([], { headers: CORS_HEADERS });
}

export async function POST(request) {
  try {
    const data = await request.json();
    const rawGesture = String(data?.gestureName || '').toUpperCase();
    const baseGesture = rawGesture.replace(/\s*\(MANUAL\)\s*$/, '');
    const match = COMMAND_MAP[baseGesture];

    return Response.json(
      {
        id: Date.now(),
        gestureName: rawGesture || 'UNKNOWN',
        confidence: typeof data?.confidence === 'number' ? data.confidence : 0.95,
        commandName: match ? match.command : 'NONE',
        executionStatus: match ? 'SUCCESS' : 'IGNORED',
        executed: Boolean(match),
        command: match ? match.command : 'NONE',
        status: match ? 'SUCCESS' : 'IGNORED',
        createdAt: new Date().toISOString(),
      },
      { headers: CORS_HEADERS }
    );
  } catch (err) {
    console.error('events POST error:', err);
    return Response.json({ error: 'Invalid event payload' }, { status: 400, headers: CORS_HEADERS });
  }
}
