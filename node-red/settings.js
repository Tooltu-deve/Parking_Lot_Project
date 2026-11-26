// Cấu hình Node-RED dùng chung cho nhóm 14. Chạy bằng: npm start (trong thư mục node-red/)
module.exports = {
    flowFile: 'flows.json',
    flowFilePretty: true, // flows.json xuống dòng đẹp -> git diff dễ đọc hơn

    // false = credentials lưu không mã hoá trong flows_cred.json (file này bị .gitignore).
    // Khi cần lưu bí mật (MongoDB, Telegram) thì dùng biến môi trường, xem README.
    credentialSecret: false,

    uiPort: process.env.PORT || 1880,

    diagnostics: { enabled: false },
    runtimeState: { enabled: false, ui: false },
    logging: { console: { level: 'info', metrics: false, audit: false } },
    editorTheme: {
        projects: { enabled: false },
        tours: false
    },
    functionExternalModules: false,
    functionGlobalContext: {}
};
