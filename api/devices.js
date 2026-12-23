const CORS_HEADERS = {
  'Access-Control-Allow-Origin': '*',
  'Access-Control-Allow-Methods': 'GET, POST, OPTIONS',
  'Access-Control-Allow-Headers': 'Content-Type',
};

const DEFAULT_DEVICES = [
  { id: 1, name: 'Living Room Light', deviceType: 'LIGHT', status: 'OFF', deviceMode: 'VIRTUAL' },
  { id: 2, name: 'Bedroom Fan', deviceType: 'FAN', status: 'OFF', deviceMode: 'VIRTUAL' },
];

export function OPTIONS() {
  return new Response(null, { status: 204, headers: CORS_HEADERS });
}

export function GET() {
  return Response.json(DEFAULT_DEVICES, { headers: CORS_HEADERS });
}
